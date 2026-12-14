// SPDX-License-Identifier: Apache-2.0
using Godot;

// Transport symbols share the same atlas plate and pressed state as the edition's controls.
public partial class Wa2DramaTransportArt : Wa2MobileSettingsButtonArt
{
    internal enum Symbol { Previous, Pause, Play, Restart, Next }
    internal Symbol Glyph;

    public override void _Draw()
    {
        base._Draw();
        Vector2 center=(Size*.5f).Round();
        DrawSetTransform(center+Vector2.Down);
        DrawGlyph(new Color(.02f,.12f,.16f,.9f));
        DrawSetTransform(center);
        DrawGlyph(Button.VisuallyPressed?new Color(1,.94f,.48f):new Color(.8f,.97f,.97f));
    }

    private void DrawGlyph(Color ink)
    {
        if(Glyph==Symbol.Pause)
        {
            DrawRect(new Rect2(-6,-7,4,14),ink);
            DrawRect(new Rect2(2,-7,4,14),ink);
        }
        else if(Glyph==Symbol.Restart)
        {
            DrawArc(Vector2.Zero,6.5f,Mathf.DegToRad(-155),Mathf.DegToRad(153),32,ink,2.2f,true);
            DrawColoredPolygon([new(-9,-7),new(-2,-3),new(-8,0)],ink);
        }
        else
        {
            int direction=Glyph==Symbol.Previous?-1:1;
            float offset=Glyph==Symbol.Play?1:-2;
            Vector2[] triangle=[new((offset-5)*direction,-7),new((offset+6)*direction,0),new((offset-5)*direction,7)];
            DrawColoredPolygon(triangle,ink);
            DrawLine(triangle[0],triangle[1],ink,1,true);
            DrawLine(triangle[1],triangle[2],ink,1,true);
            if(Glyph!=Symbol.Play)DrawRect(new Rect2(direction>0?6:-9,-7,3,14),ink);
        }
    }
}
