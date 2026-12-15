// SPDX-License-Identifier: Apache-2.0
using Godot;
using Pulse = Wa2Haptics.Pulse;

internal static class Wa2StoryHaptics
{
    internal const string Preference = "story_haptics";
    // The kick sound begins about 50 ms after the script starts the effect.
    private static readonly Pulse[] ShinKick = [
        new(.92f, .82f, Time: .050f),
        new(.64f, .26f, .075f, .060f, Release: .015f)
    ];

    // Three short motor bursts spaced three beats apart in the 16 Hz ring sound.
    private static readonly Pulse[] PhoneRing = [
        new(.76f, .27f, .130f, 0, .012f, .014f),
        new(.73f, .27f, .125f, .1875f, .012f, .014f),
        new(.68f, .24f, .105f, .375f, .012f, .014f)
    ];

    private static readonly Pulse[] TextAlert = [new(.37f, .48f, .035f, Release: .010f)];
    private static readonly Pulse[] KazusaPunch = [new(.67f, .72f, Time: .035f)];
    private static readonly Pulse[] TableBump = [new(.52f, .22f, .062f, .045f, Release: .018f)];
    private static readonly Pulse[] FistOnTable = [
        new(.68f, .46f, Time: .045f), new(.38f, .18f, .062f, .053f, Release: .020f)
    ];

    private static bool Enabled(Wa2EngineMain game) =>
        game.Script != null && game.Prefs.GetConfig(Preference) == 1 && !game.CanSkip();

    internal readonly record struct SceneCue(Wa2Script Script,uint Position,Wa2SceneFlashCues.Kind Kind);

    internal static SceneCue? MatchSceneFlash(Wa2EngineMain game,Color color,bool holdWhite,int frames)
    {
        if(color!=Colors.White || !CanPlaySceneCue(game))return null;
        var script=game.Script;
        var kind=Wa2SceneFlashCues.Find(script.ScriptName,script.ScriptPos,holdWhite,frames);
        return kind==Wa2SceneFlashCues.Kind.None?null:new SceneCue(script,script.ScriptPos,kind);
    }

    internal static void PlaySceneMessage(Wa2EngineMain game,int passage)
    {
        if(!CanPlaySceneCue(game))return;
        var script=game.Script;
        if(Wa2SceneFlashCues.IsVoicedAccent(script.ScriptName,script.ScriptPos,passage))
            PlaySceneCue(game,new SceneCue(script,script.ScriptPos,Wa2SceneFlashCues.Kind.Accent),0);
    }

    internal static void PlaySceneCue(Wa2EngineMain game,SceneCue cue,float visibleSeconds)
    {
        if(!ReferenceEquals(game.Script,cue.Script) || !CanPlaySceneCue(game))return;
        bool accent=cue.Kind==Wa2SceneFlashCues.Kind.Accent;
        float duration=accent
            ? Mathf.Clamp(visibleSeconds*.30f,.18f,.22f)
            : Mathf.Clamp(visibleSeconds*.56f,.035f,.155f);
        var pulse=accent
            ? new Pulse(.66f,.31f,duration,Attack:.012f,Release:.050f)
            : new Pulse(.38f,.55f,duration,Attack:.005f,Release:duration*.70f);
        if(!Wa2Haptics.PlayStory([pulse]))return;
#if DEBUG
        if(Wa2UiInspection.Enabled)
            GD.Print($"Story scene haptic {cue.Script.ScriptName} {cue.Position} {cue.Kind} {duration:F3}s");
#endif
    }

    private static bool CanPlaySceneCue(Wa2EngineMain game) =>
        game.State==Wa2EngineMain.GameState.GAME && !game.DemoMode && Enabled(game);

    // The common phone sounds retain the same meaning across the base and
    // localized banks. Shared landline/ringback sounds need scene context.
    private static Pulse[] PhoneSound(string script, int sound, uint position, bool looping) => (script, sound, position) switch {
        // One incoming call starts the same non-looping sample twice in succession.
        ("1011", 8193, 67784 or 68224) => null,
        (_, 8193, _) => PhoneRing,
        (_, 8459 or 8236, _) => TextAlert,
        ("2513", 2206, _) when looping => PhoneRing,
        ("7200", 2206, _) when !looping => TextAlert,
        ("2020" or "2306" or "2402" or "2502" or "2503" or "2513" or "3104" or "3207" or "3904" or "6102", 2201, _) => PhoneRing,
        _ => null
    };

    // Some scenes present a new phone event without a dedicated phone sound.
    // These are literal VM message IDs shared by the original and both English banks.
    internal static void PlayPhoneMessage(Wa2EngineMain game, int passage)
    {
        if(!Enabled(game))return;
        var script=game.Script;
        Pulse[] pulses=(script.ScriptName,passage) switch {
            ("2028",150) or ("2029",612) => PhoneRing,
            ("2321",182) => TextAlert,
            _ => null
        };
        PlayPattern(script,-1,pulses);
    }

    // Positions follow the sound opcode in the original and verified localized
    // bytecode. Anchoring to the authored sound preserves its timing and avoids
    // triggering when the engine draws an existing line after a load.
    internal static void Play(Wa2EngineMain game, int sound, bool looping = false)
    {
        if(!Enabled(game))return;
        var script=game.Script;
        var phone=PhoneSound(script.ScriptName,sound,script.ScriptPos,looping);
        if(phone!=null)
        {
            PlayPattern(script,sound,phone);
            return;
        }
        if(Wa2GameData.Current?.IsSpecialContents!=false)return;
        Pulse[] pulses = (script.ScriptName, sound, script.ScriptPos) switch {
            ("1004", 504, 42760 or 42920) => [new(.65f, .48f, Time: .010f), new(.45f, .17f, .085f, .040f, .028f, .020f)], // 190. Door strike and the frame shuddering.
            ("1005", 7, 34528 or 34808) => KazusaPunch, // keyboardist introduction
            ("1005", 9, 195416 or 196616) => ShinKick, // passage 906
            ("1007", 8113, 81344 or 81944) => [new(.49f, .65f, Time: .015f)], // 396. Startled awake.
            ("1010", 8007, 1804 or 1964) => [new(.35f, .48f, Time: .040f)], // 7. Light study-session tap.
            ("2005", 8007, 50560 or 51240) => [new(.46f, .65f, Time: .040f)], // 230. First kitchen impact.
            ("2005", 8268, 51188 or 51868) => [new(.63f, .31f, .068f, .130f, Release: .018f)], // 233. The heavier contact follows the sound's lead-in.
            ("2007", 4, 32364 or 33084) => TableBump, // Izumi bumps her head
            ("2007", 23, 46792 or 47552) => [new(.62f, .32f, Time: .045f), new(.36f, .16f, .060f, .055f, Release: .018f)], // 241. Dull bump after slipping.
            ("2019", 13, 160464 or 162304) => [new(.35f, .66f, Time: .030f)], // 759. Hand pushed aside.
            ("2019", 13, 168248 or 170128) => [new(.54f, .72f, Time: .030f)], // 809. The repeated gesture is more forceful.
            ("2024", 8152, 66644 or 67244) => [new(.51f, .25f, .085f, .055f, .010f, .018f), new(.33f, .33f, Time: .515f)], // 304. Two opening jostles in the longer commotion.
            ("2313", 8070, 28316 or 28436) => [new(.57f, .22f, .105f, .168f, .025f, .026f)], // 81. Rounded body contact as the sound swells.
            ("2313", 205, 256276 or 204004) => [new(.34f, .76f, Time: .015f)], // 1246. Box corner taps the head.
            ("3008", 9, 2764) => FistOnTable, // conference room
            ("3009", 8064, 36732 or 36812) => [new(.48f, .52f, Time: .080f)], // 134. Hand pulled away.
            ("3013", 8420, 172236 or 173316) => [new(.31f, .10f, .072f, .100f, .018f, .015f)], // 762. Gentle fingertip contact.
            ("3016", 7, 63192 or 63792) => [new(.68f, .78f, Time: .075f)], // 338. Sudden cheek impact.
            ("3101", 1900, 4892 or 4972) => [new(.38f, .49f, Time: .015f), new(.36f, .49f, Time: .645f)], // 12. Two soft knocks across a closed door.
            ("3210", 12, 218600 or 219580) => [new(.81f, .83f, Time: .185f)], // 920. Firm contact after the quiet lead-in.
            ("1010_030", 8217, 64584 or 64944) => [new(.52f, .12f, .116f, Attack: .012f, Release: .035f)], // 317. Snow cushions the landing.
            ("1010_050", 8113, 404) => [new(.56f, .63f, Time: .015f)], // 1. Sudden wake-up tap.
            _ => default
        };
        PlayPattern(script,sound,pulses);
    }

    private static void PlayPattern(Wa2Script script, int sound, Pulse[] pulses)
    {
        if (pulses is not { Length: > 0 }) return;
        if(!Wa2Haptics.PlayStory(pulses))return;
#if DEBUG
        if (Wa2UiInspection.Enabled)
            GD.Print($"Story haptic {script.ScriptName} {sound} {System.Text.Encoding.UTF8.GetString(Wa2Haptics.Encode(pulses))}");
#endif
    }
}
