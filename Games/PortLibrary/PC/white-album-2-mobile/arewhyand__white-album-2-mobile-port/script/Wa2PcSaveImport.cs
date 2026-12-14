// SPDX-License-Identifier: Apache-2.0
using System;
using System.Buffers.Binary;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;

internal static class Wa2PcSaveImport
{
    internal const int Size = 348112;
    private const int State = 0x110a0, Frame = 0x134e0, FrameSize = 53648;
    private const int LocalInts = 0x1d594, LocalFloats = 0x1dc14, LocalStride = 64;
    // Keep the registry and byte layout aligned with tools/convert_pc_saves.py.
    private static readonly string[] FlagNames = [
        "FLG_00", "SubWait_timer", "SubWhiteIn_timer", "SubWhiteOut_timer", "FLG_章管理サブ",
        "FLG_かずさ本気度", "FLG_かずさ浮気度", "FLG_雪菜好意度", "FLG_小春好意度", "FLG_千晶好意度", "FLG_麻理好意度",
        "FLG_小春ルート消滅", "FLG_千晶ルート消滅", "FLG_麻理ルート消滅", "FLG_第２部03選択肢１", "FLG_第２部03選択肢２",
        "FLG_第２部13選択肢１", "FLG_第２部14選択肢１", "FLG_第２部15選択肢１", "FLG_第２部18選択肢１", "FLG_第３部05選択肢１",
        "FLG_第３部09選択肢１", "FLG_第３部13条件１", "FLG_第３部13選択肢１", "FLG_第３部13選択肢２", "FLG_第３部14選択肢１",
        "FLG_第３部15条件２", "FLG_第３部16条件３", "FLG_第３部16選択肢２"
    ];

    internal static byte[] Convert(byte[] input, Func<string, byte[]> readResource, Func<string, bool> hasResource)
    {
        int Read(int offset) => BinaryPrimitives.ReadInt32LittleEndian(input.AsSpan(offset, 4));
        int Setting(int index) => Read(State + index * 4);
        ReadOnlySpan<byte> Slice(int offset, int length) => input.AsSpan(offset, length);
        static InvalidDataException Invalid(string reason) => new(reason);

        if (input.Length != Size || Read(0) != 2 || !Slice(0x134d4, 4).SequenceEqual("1.00"u8) || Read(0x134d8) != 4)
            throw Invalid("This Windows save format is unsupported. Choose a compatible PC v2 save or a save exported by the app.");
        if (Slice(Frame + FrameSize, 4 * FrameSize).ContainsAnyExcept((byte)0))
            throw Invalid("This Windows save has nested script frames. Save at a regular dialogue line on PC and try again.");

        var scriptField = Slice(0x203d8, 8);
        int scriptEnd = scriptField.IndexOf((byte)0);
        string script = Encoding.ASCII.GetString(scriptEnd < 0 ? scriptField : scriptField[..scriptEnd]);
        int position = Read(0x1c18c), function = Read(0x1c01c);
        bool dialogue = function is 0x82 or 0x83 or 0x85;
        if (!Regex.IsMatch(script, @"\A[123][0-9]{3}(?:_[0-9]{1,3})?\z"))
            throw Invalid("This Windows save is outside the supported main-game chapters.");
        if (!dialogue && function != 0xd1)
            throw Invalid("This Windows save was made during an unsupported game action. Advance to a dialogue line or route choice, save again, and import that file.");
        byte[] code = readResource(script + ".bnr");
        if (code == null || position < 8 || position >= code.Length || position % 4 != 0 ||
            !code.AsSpan(0, 4).SequenceEqual("LSCR"u8) ||
            BinaryPrimitives.ReadInt32LittleEndian(code.AsSpan(position - 8)) != 4 ||
            BinaryPrimitives.ReadInt32LittleEndian(code.AsSpan(position - 4)) != function ||
            !hasResource(script + ".txt"))
            throw Invalid("The saved passage does not match the active game scripts. Choose the same game version and translation used on Windows.");

        int bg = Setting(6), bgType = Setting(11);
        string backdrop = bgType switch {
            1 => FormattableString.Invariant($"v{bg:000000}.tga"),
            2 => FormattableString.Invariant($"h{bg:000000}.tga"),
            _ => FormattableString.Invariant($"B{bg / 10:0000}{bg % 10}{Setting(19)}.tga")
        };
        if (!hasResource(backdrop)) throw Invalid("The saved scene image is missing from this game installation.");

        int jumps = Read(0x203d4), args = Read(0x1d590), choices = Setting(412);
        if (jumps is < 0 or > 15 || args is < 0 or > 256 || choices is < 0 or > 3 || choices > 0 && args == 0)
            throw Invalid("Invalid Windows save script state.");
        int[] flags = ReadFlags(input);

        using var stream = new MemoryStream();
        using var output = new BinaryWriter(stream);
        var pcText = new Wa2Encoding();
        string Text(int offset, int length)
        {
            int terminator = Slice(offset, length).IndexOf((byte)0);
            return pcText.GetString(input, offset, terminator >= 0 ? terminator : length);
        }
        void Fields(params int[] values) { foreach (int value in values) output.Write(value); }
        void Fixed(byte[] bytes, int length)
        {
            if (bytes.Length > length) throw Invalid("A saved text field is too long for the mobile format.");
            output.Write(bytes);
            output.Write(new byte[length - bytes.Length]);
        }
        void DisplayText(int offset, int sourceLength, int fieldLength)
        {
            string text=Text(offset,sourceLength);
            int count=Math.Min(text.Length,fieldLength/2);
            // The mobile format uses fixed-width UTF-16 captions. Keep the
            // interpreter state intact and trim at a complete character.
            if(count>0 && count<text.Length && char.IsHighSurrogate(text[count-1]))count--;
            Fixed(Encoding.Unicode.GetBytes(text[..count]),fieldLength);
        }

        for (int i = 0; i < 8; i++) output.Write((int)BinaryPrimitives.ReadUInt16LittleEndian(Slice(8 + 2 * i, 2)));
        for (int y = 0; y < 144; y++)
        for (int x = 0; x < 256; x++)
        {
            int pixel = 0x58 + (y * 128 / 144 * 128 + x / 2) * 4;
            output.Write(input[pixel + 2]); output.Write(input[pixel + 1]); output.Write(input[pixel]);
        }

        Fixed(Encoding.ASCII.GetBytes(script), 8);
        Fields(Setting(2313), Setting(2314), Setting(2316), Setting(2315));
        DisplayText(State + 546, 1024, 1024);
        DisplayText(State + 1572, 16, 16);
        output.Write(position);
        Fields(flags);
        foreach (int locals in new[] { LocalInts, LocalFloats })
        for (int i = 0; i < 26; i++)
        {
            int offset = locals + i * LocalStride;
            if (Slice(offset + 4, LocalStride - 4).ContainsAnyExcept((byte)0))
                throw Invalid("This Windows save uses unsupported nested local variables.");
            output.Write(Read(offset));
        }
        output.Write(jumps);
        for (int i = 0; i < jumps; i++)
        {
            int start = 0x1e4a8 + i * 532;
            int count = Read(start + 4), end = Read(start + 12);
            if (count is < 0 or > 64 || end < 0 || end > code.Length)
                throw Invalid("A saved jump does not match the active scripts.");
            for (int j = 0; j < count; j++)
            {
                int target = Read(start + 16 + j * 4);
                if (target < 0 || target > code.Length) throw Invalid("A saved jump does not match the active scripts.");
            }
            Fields(Read(start), count, end, Read(start + 528));
            output.Write(Slice(start + 16, 512));
        }
        output.Write(args);
        for (int i = 0; i < args; i++)
        {
            int start = 0x1c190 + i * 20;
            int command = Read(start), type = Read(start + 4), pointer = Read(start + 8);
            int real = Read(start + 12), value = Read(start + 16);
            if (command == 0 && type == 0 && pointer == 0 && real == 0 && value == 0) Fields(5, 3, 0, 0, 0);
            else if (pointer == 0 && command is 1 or 2 or 3 or 5 && type is 0 or 3 or 4) Fields(command, type, 0, value, real);
            else throw Invalid("This Windows save contains an unsupported script argument.");
        }

        var characters = Enumerable.Range(0, 8).Where(i => Setting(48 + i) != 0).ToArray();
        output.Write(characters.Length);
        foreach (int i in characters)
        {
            int slot = Setting(76 + i);
            if (slot is < 0 or > 10) throw Invalid("Invalid character position in the Windows save.");
            Fields(slot, Setting(56 + i), Setting(64 + i));
        }
        output.Write(choices);
        for (int i = 0; i < choices; i++)
        {
            DisplayText(State + 1652 + i * 256, 256, 64);
            Fields(input[State + 941 * 4 + i], input[State + 943 * 4 + i], input[State + 945 * 4 + i]);
        }
        Fields(Setting(19), Setting(1091), 0);
        Fixed(Encoding.Unicode.GetBytes(backdrop), 32);
        output.Write(Slice(State + 36, 8));
        output.Write((float)Setting(7)); output.Write((float)Setting(8));
        Fields(0, bgType, 0, 0, 0, 0);
        int music = Enumerable.Range(0, 4).FirstOrDefault(i => Setting(963 + i) != 0 && Setting(959 + i) >= 0, -1);
        if (music < 0) Fields(-1, 0, 255);
        else Fields(Setting(959 + music), Setting(967 + music), Setting(971 + music));
        output.Write(dialogue ? Read(0x1c050) : 0);
        output.Write(new byte[16]);
        Fields(BinaryPrimitives.ReadUInt16LittleEndian(Slice(State + 538, 2)), function == 0x82 ? 1 : 2);
        output.Write(false);
        // The mobile VM has ten sound channels. Omit PC-only audio channels.
        var sounds = Enumerable.Range(0, 10).Where(i => Setting(975 + i) != 0 && Setting(1007 + i) != 0).ToArray();
        output.Write(sounds.Length);
        foreach (int i in sounds)
        {
            Fields(i, Setting(991 + i), Setting(1023 + i));
            output.Write(true);
        }
        output.Write(Setting(409) != 0);
        output.Write(0); // No parent frames.
        output.Write(Setting(956) != 0);
        Fields(0, 0); // No transient sprites or weather.
        return stream.ToArray();
    }

    private static int[] ReadFlags(byte[] input)
    {
        int Read(int offset) => BinaryPrimitives.ReadInt32LittleEndian(input.AsSpan(offset, 4));
        var encoding = Encoding.GetEncoding(932);
        int offset = 0x54cb4;
        if (Read(offset) != FlagNames.Length) throw new InvalidDataException("Unknown Windows save variable registry.");
        offset += 4;
        var flags = new int[FlagNames.Length];
        for (int i = 0; i < flags.Length; i++)
        {
            if (input.Length - offset < 4) throw new InvalidDataException("Truncated Windows save variables.");
            int length = Read(offset);
            offset += 4;
            if (length is < 1 or > 256 || length > input.Length - offset - 5 || input[offset + length - 1] != 0 ||
                input[offset + length] != 3 || encoding.GetString(input, offset, length - 1) != FlagNames[i])
                throw new InvalidDataException("Unknown Windows save variable registry.");
            flags[i] = Read(offset + length + 1);
            offset += length + 5;
        }
        if (offset != input.Length) throw new InvalidDataException("Unexpected data in the Windows save.");
        return flags;
    }
}
