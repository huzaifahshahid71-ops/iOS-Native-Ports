// SPDX-License-Identifier: Apache-2.0
using Godot;

public partial class OptionsMenu
{
    private void AddWindowVisibilityControls()
    {
        var normal=Wa2Resource.GetTgaImage("sys_03100.tga");
        using(var source=normal.GetImage())
        using(var clean=Wa2PhoneTheme.RemoveButtonMatte(source))
            if(clean!=null)normal=ImageTexture.CreateFromImage(clean);
        var selected=Wa2Resource.GetTgaImage("sys_03201.tga");
        _windowToggleRoot=new Control {Name="WindowVisibility",Position=new Vector2(384,270),Size=new Vector2(84,60),MouseFilter=MouseFilterEnum.Pass};
        PageList.GetChild(0).AddChild(_windowToggleRoot);
        var group=new ButtonGroup();
        for(int n=0;n<2;n++)
        {
            bool show=n==0;var area=new Rect2(384,270+n*30,84,30);
            var button=new Wa2Button {Name=show?"WindowOn":"WindowOff",ToggleMode=true,ButtonGroup=group,
                TextureNormal=new AtlasTexture {Atlas=normal,Region=area},TexturePressed=new AtlasTexture {Atlas=selected,Region=area},
                Position=new Vector2(0,n*30),Size=new Vector2(84,30),IgnoreTextureSize=true,
                StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,ActionMode=BaseButton.ActionModeEnum.Release,
                ClickStream=WaitNormalBtn.ClickStream};
            _windowToggleRoot.AddChild(button);
            button.Pressed+=()=>{
                _engine.Prefs.SetConfig("win_disp",show?1:0);
                _engine.AdvMain.UpdateWindowAlpha();UpdateOption();
            };
            if(show)WindowOnButton=button;else WindowOffButton=button;
        }
    }
}
