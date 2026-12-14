// SPDX-License-Identifier: Apache-2.0
using Godot;

// Original save metadata font: ASCII 32..63 in 12x16 cells. Preserve the
// complete glyph cell, authored alpha and cyan/white ink. No font synthesis,
// recoloring, extracted textures or system-font dependency is needed.
public partial class Wa2SaveDigits : Control
{
    private Texture2D _atlas;
    private string _text="";
    public bool RightAligned;
    public string Text {get=>_text;set{_text=value??"";QueueRedraw();}}
    public override void _Ready()
    {
        MouseFilter=MouseFilterEnum.Ignore;
        _atlas=Wa2Resource.GetTgaImage("sys_01013.tga");
        Resized+=QueueRedraw;
    }
    public override void _Draw()
    {
        if(_atlas==null)return;
        float x=RightAligned?Size.X-Text.Length*12:0;
        foreach(char c in Text){
            int cell=c-32;
            if(cell>0 && cell<32)
                DrawTextureRectRegion(_atlas,new Rect2(x,0,12,16),
                    new Rect2(cell%16*12,cell/16*16,12,16));
            x+=12;
        }
    }
}
