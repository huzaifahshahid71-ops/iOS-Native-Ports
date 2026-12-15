// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

// The source Options tabs are 192 x 32. Keep their artwork and new caption
// in that coordinate system, including the shared bottom rule at y=38.
// The parent reserves a larger touch target beyond the authored artwork.
public partial class Wa2OptionTabArt : Control
{
    internal const float MobileTabHeight=50;
    public Wa2Button Button;
    public Texture2D Atlas;
    public int OriginalIndex;
    public bool Selected;
    private bool _pending;
    public int ArtworkRow=>Button.AuthoredHover||_pending?32:Selected?0:64;

    public static Rect2 GetMobileStrip(Rect2 content, bool portrait, float bodyTop)
    {
        // Keep the portrait strip below the logo. On narrow landscape
        // windows, shorten the strip enough for the logo to remain beside it.
        float width=Math.Clamp(content.Size.X-(portrait?60:258),176,portrait?504:420);
        return new Rect2(content.End.X-8-width,Math.Max(content.Position.Y,bodyTop+(portrait?72:-8)),width,MobileTabHeight);
    }

    public override void _Ready()
    {
        MouseFilter=MouseFilterEnum.Ignore;Size=new Vector2(192,32);
        Button.Resized+=Layout;
        Button.AuthoredHoverChanged+=_=>Refresh();
        Layout();Refresh();
    }
    private void Layout()
    {
        float scale=Button.Size.X/192f;
        Scale=Vector2.One*scale;Position=new Vector2(0,39-32*scale);
    }
    private void Refresh()
    {
        QueueRedraw();
    }
    public void SetPending(bool pending){_pending=pending;Refresh();}
    public void SetSelected(bool selected){Selected=selected;Refresh();}
    public override void _Draw()
    {
        if(Atlas==null)return;
        float row=ArtworkRow;
        if(OriginalIndex<3)
        {
            DrawTextureRectRegion(Atlas,new Rect2(0,0,192,32),new Rect2(OriginalIndex*192,row,192,32));
            return;
        }
        // Reuse Option 1's complete tab and lettering. Replace only its
        // numeral, using the adjacent blank pixels for the plate underneath.
        const int numeralLeft=141,numeralRight=157;
        DrawTextureRectRegion(Atlas,new Rect2(0,0,numeralLeft,32),new Rect2(0,row,numeralLeft,32));
        DrawTextureRectRegion(Atlas,new Rect2(numeralLeft,0,numeralRight-numeralLeft,32),new Rect2(numeralRight,row,1,32));
        DrawTextureRectRegion(Atlas,new Rect2(numeralRight,0,192-numeralRight,32),new Rect2(numeralRight,row,192-numeralRight,32));
        var face=Wa2MenuTypography.Tab;
        const int size=26;
        var ink=row==32?new Color(.99f,.90f,.43f):row==0?new Color(.85f,.98f,1f):new Color(.52f,.65f,.69f);
        var center=new Vector2(148-face.GetStringSize("4",fontSize:size).X/2,25);
        DrawString(face,center+new Vector2(0,1),"4",fontSize:size,modulate:new Color(.10f,.25f,.29f,.48f));
        DrawString(face,center,"4",fontSize:size,modulate:ink);
    }
}
