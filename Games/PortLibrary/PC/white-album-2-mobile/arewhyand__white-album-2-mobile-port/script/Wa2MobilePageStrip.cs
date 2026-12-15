// SPDX-License-Identifier: Apache-2.0
using Godot;

// Original PAGE strip: the two archive layers have opposite atlas order in
// Options and Save/Load. Preserve the left fade, caption and rule separately
// so responsive widths do not stretch the bitmap lettering.
public partial class Wa2MobilePageStrip : Control
{
    public Texture2D Atlas;
    public bool SavePages;
    public float ArtworkHeight=22;
    public override void _Draw()
    {
        if(Atlas==null || Size.X<96)return;
        float matteY=SavePages?48:0,inkY=SavePages?0:48;
        float fade=96,scale=ArtworkHeight/32,top=38-38*scale;
        // Artwork follows the tab's proportional height; its invisible touch
        // region stays 44 points. Do not turn the original narrow matte into
        // a tall empty panel simply to accommodate that hitbox.
        DrawTextureRectRegion(Atlas,new Rect2(0,top,fade,48*scale),new Rect2(0,matteY,160,48));
        DrawTextureRectRegion(Atlas,new Rect2(fade,top,Size.X-fade,48*scale),new Rect2(400,matteY,1,48));
        DrawTextureRectRegion(Atlas,new Rect2(0,38,96,3),new Rect2(0,inkY+38,160,3));
        DrawTextureRectRegion(Atlas,new Rect2(96,38,Size.X-96,3),new Rect2(400,inkY+38,1,3));
        DrawTextureRectRegion(Atlas,new Rect2(34,29.2f,24,7.8f),new Rect2(SavePages?138:118,inkY+24,40,13));
    }
}
