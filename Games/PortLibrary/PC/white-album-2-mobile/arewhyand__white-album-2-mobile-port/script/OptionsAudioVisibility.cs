// SPDX-License-Identifier: Apache-2.0
using Godot;

public partial class OptionsMenu
{
    private void AddAudioVisibilityControls()
    {
        var normal=Wa2Resource.GetTgaImage("sys_03101.tga");
        using(var source=normal.GetImage())
        using(var clean=Wa2PhoneTheme.RemoveButtonMatte(source))
            if(clean!=null)normal=ImageTexture.CreateFromImage(clean);
        var selected=Wa2Resource.GetTgaImage("sys_03211.tga");
        var hover=Wa2Resource.GetTgaImage("sys_03210.tga");
        for(int bus=0;bus<4;bus++){
            int channel=bus;
            var root=new Control {Name="AudioEnabled"+bus,Position=new Vector2(390,118+bus*40),Size=new Vector2(80,36),MouseFilter=MouseFilterEnum.Pass};
            _audioToggleRoots[bus]=root;PageList.GetChild(1).AddChild(root);
            var group=new ButtonGroup();
            for(int n=0;n<2;n++){
                bool enabled=n==0;var area=new Rect2(390,118+bus*40+n*18,80,18);
                var button=new Wa2Button {Name=enabled?"VolumeOn":"VolumeOff",ToggleMode=true,ButtonGroup=group,
                    TextureNormal=new AtlasTexture {Atlas=normal,Region=area},TexturePressed=new AtlasTexture {Atlas=selected,Region=area},
                    Position=new Vector2(0,n*18),Size=new Vector2(80,18),IgnoreTextureSize=true,
                    StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,ActionMode=BaseButton.ActionModeEnum.Release,
                    ClickStream=WaitNormalBtn.ClickStream};
                root.AddChild(button);
                button.Pressed+=()=>{_engine.Prefs.SetAudioEnabled(channel,enabled);UpdateOption();};
                if(enabled)AudioOnButtons[bus]=button;else AudioOffButtons[bus]=button;
            }
        }
        for(int n=0;n<2;n++){
            bool voice=n==1;var region=new Rect2(944,196+n*40,56,40);
            var button=new Wa2Button {Name=voice?"PreviewVoice":"PreviewEffects",Position=region.Position,Size=region.Size,
                TextureNormal=new AtlasTexture {Atlas=normal,Region=region},
                HoverArtwork=new AtlasTexture {Atlas=hover,Region=region},
                TexturePressed=new AtlasTexture {Atlas=selected,Region=region},
                IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,
                ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=WaitNormalBtn.ClickStream};
            PageList.GetChild(1).AddChild(button);AudioPreviewButtons[n]=button;
            button.Pressed+=()=>_engine.SoundMgr.PlayOptionsPreview(voice);
        }
    }
}
