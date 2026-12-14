// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Text;
using System.Collections.Generic;
using System.Linq;

// Bounded preflight of the EXISTING WA2 serializer, before touching the live VM.
// This is deliberately game-specific; ReaderSaveStore knows nothing of WA2.
public static class Wa2SaveFormat
{
    public readonly record struct ScriptLocation(string Name, uint Position);
    public static void Validate(byte[] payload) => Inspect(payload);

    public static List<ScriptLocation> Inspect(byte[] payload) => Inspect(payload, out _, out _, out _);

    internal static List<ScriptLocation> Inspect(byte[] payload, out int currentMessage, out string translation,
        out (string Script, int Slot) currentOrigin)
    {
        currentMessage = 0;
        translation = null;
        currentOrigin = default;
        try
        {
            using var stream = new MemoryStream(payload, false);
            using var r = new BinaryReader(stream, new UTF8Encoding(false, true));
            void Skip(int size)
            {
                if (size < 0 || size > stream.Length - stream.Position) throw new InvalidDataException("Truncated save.");
                stream.Position += size;
            }
            int Count(int max, int stride)
            {
                uint value = r.ReadUInt32();
                if (value > max || value > (stream.Length - stream.Position) / stride)
                    throw new InvalidDataException("Invalid saved collection length.");
                return (int)value;
            }
            void Bool() { if (r.ReadByte() > 1) throw new InvalidDataException("Invalid saved boolean."); }
            void Floats(int count)
            {
                for (int i = 0; i < count; i++) if (!float.IsFinite(r.ReadSingle())) throw new InvalidDataException("Invalid saved number.");
            }
            string Name()
            {
                byte[] bytes = r.ReadBytes(8);
                if (bytes.Length != 8) throw new EndOfStreamException();
                string name = Encoding.ASCII.GetString(bytes).TrimEnd('\0');
                if (name.Length == 0) throw new InvalidDataException("Missing saved script.");
                foreach (char c in name) if (!char.IsAsciiLetterOrDigit(c) && c != '_') throw new InvalidDataException("Invalid saved script name.");
                return name;
            }
            void ScriptTail()
            {
                int jumps = Count(4096, 528);
                for (int i = 0; i < jumps; i++)
                {
                    Skip(4);
                    if (r.ReadUInt32() > 64) throw new InvalidDataException("Invalid saved jump table.");
                    Skip(520);
                }
                int args = Count(4096, 20);
                for (int i = 0; i < args; i++)
                {
                    uint cmd = r.ReadUInt32(), type = r.ReadUInt32();
                    r.ReadInt32(); int value = r.ReadInt32(); Floats(1);
                    if (cmd > 6 || (type != 0 && type != 3 && type != 4 && type != uint.MaxValue) ||
                        (type != 3 && type != 4 && cmd == 1 && (value < 0 || value >= 29)) ||
                        (type != 3 && type != 4 && cmd == 2 && (value < 0 || value >= 52)))
                        throw new InvalidDataException("Invalid saved script argument.");
                }
            }
            int year = r.ReadInt32(), month = r.ReadInt32(), weekday = r.ReadInt32(), day = r.ReadInt32();
            int hour = r.ReadInt32(), minute = r.ReadInt32(), second = r.ReadInt32(), millis = r.ReadInt32();
            _ = new DateTime(year, month, day, hour, minute, second, millis);
            if (weekday < 0 || weekday > 6) throw new InvalidDataException("Invalid save date.");
            Skip(0x1b000);
            string current = Name();
            Skip(16 + 1024 + 16);
            var scripts = new List<ScriptLocation> { new(current, r.ReadUInt32()) };
            Skip(29 * 4 + 26 * 4); Floats(26); ScriptTail();
            Skip(Count(64, 12) * 12); // Characters
            Skip(Count(256, 76) * 76); // Choices
            Skip(12 + 32); Floats(4); Skip(24 + 12);
            currentMessage = r.ReadInt32();
            Skip(16 + 8); Bool();
            int sounds = Count(10, 13);
            var channels = new HashSet<uint>();
            for (int i = 0; i < sounds; i++)
            {
                uint channel = r.ReadUInt32();
                if (channel >= 10 || !channels.Add(channel)) throw new InvalidDataException("Invalid saved sound channel.");
                Skip(8); Bool();
            }
            Bool();
            int parents = Count(256, 228);
            for (int i = 0; i < parents; i++)
            {
                scripts.Add(new(Name(), r.ReadUInt32())); Skip(26 * 4); Floats(26); ScriptTail();
            }
            Bool();
            int sprites = Count(4096, 72);
            var spriteIds = new HashSet<uint>();
            for (int i = 0; i < sprites; i++)
            {
                if (!spriteIds.Add(r.ReadUInt32())) throw new InvalidDataException("Duplicate saved sprite.");
                Skip(32);
                if (r.ReadUInt32() > 1) throw new InvalidDataException("Invalid saved sprite type.");
                Floats(5); Skip(8); Floats(1);
            }
            if (stream.Position == stream.Length) return scripts; // Legacy save without weather/history.
            uint weather = r.ReadUInt32();
            if (weather > 1) throw new InvalidDataException("Invalid saved weather.");
            if (weather == 1)
            {
                Skip(16);
                if (r.ReadUInt32() > 100000) throw new InvalidDataException("Invalid saved particle count.");
                Skip(8);
            }
            if (stream.Position == stream.Length) return scripts;
            if (r.ReadUInt32() != 0x4c423257) throw new InvalidDataException("Unsupported saved history.");
            uint historyVersion = r.ReadUInt32();
            if (historyVersion is not (1 or 2)) throw new InvalidDataException("Unsupported saved history version.");
            string Text(int max = 64 * 1024) => new UTF8Encoding(false, true).GetString(r.ReadBytes(Count(max, 1)));
            (string Script, int Slot) Origins(int max)
            {
                int count = Count(max, 8);
                (string Script, int Slot) last = default;
                for (int n = 0; n < count; n++)
                {
                    string script = Text(8);
                    if (script.Length == 0 || script.Any(c => !char.IsAsciiLetterOrDigit(c) && c != '_')) throw new InvalidDataException("Invalid dialogue source.");
                    uint slot = r.ReadUInt32();
                    if (slot == 0 || slot > 1000000) throw new InvalidDataException("Invalid dialogue slot.");
                    last = (script, (int)slot);
                }
                return last;
            }
            if (historyVersion >= 2)
            {
                string hash = Text(64);
                if (hash.Length != 0 && (hash.Length != 64 || hash.Any(c => !char.IsAsciiHexDigit(c)))) throw new InvalidDataException("Invalid translation identity.");
                translation = hash;
                Text(); Text(); currentOrigin = Origins(256); Origins(1);
            }
            int entries = Count(256, 16);
            for (int i = 0; i < entries; i++)
            {
                for (int s = 0; s < 2; s++)
                {
                    int length = Count(64 * 1024, 1);
                    new UTF8Encoding(false, true).GetString(r.ReadBytes(length));
                }
                Skip(4); Skip(Count(64, 16) * 16);
                if (historyVersion >= 2) { Origins(256); Origins(1); }
            }
            if (stream.Position != stream.Length) throw new InvalidDataException("Unrecognized trailing save data.");
            return scripts;
        }
        catch (Exception ex) when (ex is EndOfStreamException or ArgumentException)
        { throw new InvalidDataException("Invalid or truncated WA2 save.", ex); }
    }
}
