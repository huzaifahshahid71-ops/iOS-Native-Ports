// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;

internal static class Wa2SceneFlashCues
{
    internal enum Kind { None, Flash, Accent }
    private readonly record struct Sequence(uint First,uint Accent,int FlashFrames=15,int AccentFrames=0);

    // VM offsets after the visual opcode. Localized banks can split a
    // chapter or insert instructions, so the verified offsets are explicit.
    // A held white frame is the accent. Its subsequent fade-out has no cue.
    private static readonly Dictionary<string,Sequence[]> Sequences=new(StringComparer.Ordinal)
    {
        ["1012_030"]=[new(103992,104268,15,60)],
        ["1012_030_2"]=[new(48868,49144,15,60), new(48908,49184,15,60)],
        ["2031"]=[
            new(190444,190584), new(191836,191976), new(291624,291764), new(293016,293156),
            new(324172,324312), new(325564,325704), new(387204,387344), new(388596,388736)],
        ["2031_2"]=[new(49288,49428)],
        ["2031_3"]=[new(79976,80116), new(112804,112944)],
        ["2031_4"]=[new(13236,13376)],
        ["2312"]=[new(112460,112600), new(112652,112792)],
        ["2312_2"]=[new(32784,32924)],
        ["2313"]=[
            new(123320,123472,15,120), new(123560,123712,15,120), new(283804,283944), new(284788,284928),
            new(304572,304712), new(305556,305696)],
        ["2313_2"]=[new(52224,52376,15,120)],
        ["2313_3"]=[new(16440,16580), new(37488,37628)],
        ["2401"]=[new(83768,83908), new(83816,83956)],
        ["2401_2"]=[new(50484,50624)],
        ["2402"]=[
            new(118784,118924), new(118976,119116), new(149320,149472,15,120), new(188632,188784,15,120),
            new(188884,189036,15,120), new(284576,284716), new(284948,285088), new(302000,302140),
            new(302372,302512)],
        ["2402_2"]=[new(34712,34852)],
        ["2402_3"]=[new(13856,13996), new(31320,31460)],
        ["2504"]=[new(121356,121496), new(122004,122144)],
        ["2504_2"]=[new(23444,23584)],
        ["2507"]=[new(116996,117136), new(117092,117232)],
        ["2507_2"]=[new(52620,52760)],
        ["2511"]=[new(39096,39236), new(39168,39308), new(57332,57472), new(57404,57544), new(68148,68288), new(68220,68360)],
        ["2511_2"]=[new(17556,17696), new(35872,36012), new(46728,46868)],
        ["2513"]=[new(157748,157888), new(158660,158800)],
        ["2513_2"]=[new(13492,13632)],
        ["3001"]=[new(71912,72052), new(72092,72232)],
        ["3001_2"]=[new(31636,31776)],
        ["3015"]=[new(38944,39084), new(38956,39096), new(64348,64488), new(64360,64500), new(73348,73488), new(73360,73500)],
        ["3015_2"]=[new(36684,36824), new(62088,62228), new(71088,71228)],
        ["3210"]=[
            new(258492,258632), new(259596,259736), new(268632,268772), new(269736,269876),
            new(281968,282108), new(283072,283212)],
        ["3210_2"]=[new(28384,28524), new(38564,38704), new(51900,52040)],
        ["3901"]=[new(45312,45452), new(45324,45464), new(45552,45692)],
        ["3901_2"]=[new(43400,43540)],
        ["3902"]=[new(104968,105108), new(105148,105288), new(122072,122212), new(122252,122392)],
        ["3902_3"]=[new(12740,12880), new(29924,30064)],
        ["3906"]=[new(96660,96800), new(96828,96968)],
        ["3906_2"]=[new(24096,24236)],
        ["3907"]=[
            new(81140,81280), new(81224,81364), new(101708,101848), new(101792,101932),
            new(171960,172100), new(172080,172220)],
        ["3907_2"]=[new(15532,15672), new(36100,36240)],
        ["3907_3"]=[new(4304,4444)],
        ["5102"]=[new(8504,8644,20,0), new(8516,8656,20,0)],
    };

    internal static Kind Find(string script,uint position,bool holdWhite,int frames)
    {
        if(!Sequences.TryGetValue(script,out var sequences))return Kind.None;
        foreach(var sequence in sequences)
        {
            if(!holdWhite && frames==sequence.FlashFrames &&
                (position==sequence.First || position==sequence.First+76))return Kind.Flash;
            if(position==sequence.Accent && frames==sequence.AccentFrames &&
                holdWhite==(sequence.AccentFrames==0))return Kind.Accent;
        }
        return Kind.None;
    }

    // This replay segment has a voiced beat without a screen effect. The
    // same passage is retained in the split English script.
    internal static bool IsVoicedAccent(string script,uint position,int passage)=>
        passage==223 && (script,position) is ("3902",46092 or 46188) or ("3902_2",2772);
}
