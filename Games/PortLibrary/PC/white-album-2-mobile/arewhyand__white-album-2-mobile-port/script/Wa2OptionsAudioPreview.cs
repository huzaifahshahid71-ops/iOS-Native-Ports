// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class Wa2SoundMgr
{
    // Separate from the narrative channels: previewing a level must not replace
    // the current line, add a backlog voice, or complete its script wait.
    private Wa2VoiceAudio _optionsPreview;
    private readonly Random _optionsPreviewRandom=new();
    private static readonly (int character,int script,int line)[] OptionsVoiceSamples=
        {(1,2503,99),(2,2002,242),(3,2027,223),(4,2001,86),(5,2001,198)};
    public bool OptionsPreviewPlaying=>_optionsPreview?.Playing==true;
    public string OptionsPreviewBus=>_optionsPreview?.Bus.ToString()??"";

    public bool PlayOptionsPreview(bool voice)
    {
        StopOptionsPreview();
        int bus=voice?3:2;
        if(!_engine.Prefs.AudioEnabled(0) || !_engine.Prefs.AudioEnabled(bus))return false;
        int character=-1;
        AudioStream stream=null;
        if(voice){
            int start=_optionsPreviewRandom.Next(OptionsVoiceSamples.Length);
            for(int n=0;n<OptionsVoiceSamples.Length;n++){
                var sample=OptionsVoiceSamples[(start+n)%OptionsVoiceSamples.Length];
                string name=$"{sample.script:D4}_{sample.line:D4}_{sample.character:D2}.ogg";
                if(!_engine.Prefs.CanPlayCharVoice(sample.character) || !Wa2Resource.FileDic.ContainsKey(name))continue;
                stream=Wa2Resource.GetVoiceStream(sample.script,sample.line,sample.character);
                character=sample.character;break;
            }
        }else if(Wa2Resource.FileDic.ContainsKey("se_8101.wav") || Wa2Resource.FileDic.ContainsKey("se_8101.ogg"))
            stream=Wa2Resource.GetSeStream(8101);
        if(stream==null)return false;
        if(_optionsPreview==null){
            _optionsPreview=new Wa2VoiceAudio {Name="OptionsPreview"};AddChild(_optionsPreview);
            _optionsPreview.Finished+=StopOptionsPreview;
        }
        _optionsPreview.Bus=voice?"VOICE":"SE";
        _optionsPreview.Chr=character;
        _optionsPreview.PlaySound(stream,false,255);
        return true;
    }
    public void StopOptionsPreview()=>_optionsPreview?.StopStream(0);
}
