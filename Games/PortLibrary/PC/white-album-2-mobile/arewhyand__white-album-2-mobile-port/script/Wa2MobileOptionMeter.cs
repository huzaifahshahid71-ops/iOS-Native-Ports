// SPDX-License-Identifier: Apache-2.0
using Godot;

// Paint the actively scrubbed segment with the shape of the original meter.
public partial class Wa2MobileOptionMeter : Control
{
    public TextureProgressBar Meter;
    public int HeldSegment {get;private set;}=-1;
    internal int Segments { get; init; }
    private int VisualSteps=>Segments>0?Segments:(int)Meter.MaxValue;
    private static readonly Color Outline=new(1f,.957f,.361f);
    private static readonly Color PreviewInk=new(.40f,.47f,.29f);
    private Texture2D _preview;
    private int _startValue;
    private int _feedbackSegment=-1;
    private Color _meterTint;

    public void Scrub(Vector2 position,bool commit,bool feedback=false)
    {
        var track=Meter.GetGlobalRect();
        float ratio=Mathf.Clamp((position.X-track.Position.X)/track.Size.X,0,1);
        int steps=VisualSteps;
        if(HeldSegment<0)
        {
            // Live changes still drive the audio. Draw a separate preview so
            // the newly selected segments stay distinct from the original fill.
            _startValue=Mathf.RoundToInt((float)Meter.Ratio*steps);
            _meterTint=Meter.SelfModulate;
            Meter.SelfModulate=new Color(_meterTint,0);
        }
        HeldSegment=Mathf.Clamp(Mathf.FloorToInt(ratio*steps),0,steps-1);
        if(commit)Meter.Value=Mathf.RoundToInt(ratio*(float)Meter.MaxValue);
        if(feedback && _feedbackSegment!=HeldSegment)
        {
            _feedbackSegment=HeldSegment;
            Wa2Haptics.Adjust();
        }
        QueueRedraw();
    }

    public void Release()
    {
        if(HeldSegment<0)return;
        HeldSegment=-1;
        _feedbackSegment=-1;
        Meter.SelfModulate=_meterTint;
        QueueRedraw();
    }

    internal void ShowCurrent()
    {
        var track=Meter.GetGlobalRect();
        int steps=VisualSteps;
        float segment=Mathf.Clamp(Mathf.RoundToInt((float)Meter.Ratio*steps),0,steps-1)+.5f;
        Scrub(new Vector2(track.Position.X+track.Size.X*segment/steps,track.GetCenter().Y),commit:false);
    }

    public override void _Draw()
    {
        if(HeldSegment<0)return;
        var original=Meter.TextureProgress;
        if(_preview==null)
        {
            using var image=original.GetImage();
            for(int y=0;y<image.GetHeight();y++)
                for(int x=0;x<image.GetWidth();x++)
                {
                    var source=image.GetPixel(x,y);
                    float shade=.88f+.12f*Mathf.Max(source.R,Mathf.Max(source.G,source.B));
                    image.SetPixel(x,y,new Color(PreviewInk.R*shade,PreviewInk.G*shade,PreviewInk.B*shade,source.A));
                }
            _preview=ImageTexture.CreateFromImage(image);
        }

        float sourceHeight=original.GetHeight();
        float sourceStep=original.GetWidth()/(float)VisualSteps;
        float stepWidth=Size.X/VisualSteps;
        int originalSteps=Mathf.Min(_startValue,HeldSegment);
        int previewSteps=HeldSegment-originalSteps;
        if(originalSteps>0)
            DrawTextureRectRegion(original,new Rect2(0,0,originalSteps*stepWidth,Size.Y),
                new Rect2(0,0,originalSteps*sourceStep,sourceHeight),_meterTint);
        if(previewSteps>0)
            DrawTextureRectRegion(_preview,new Rect2(originalSteps*stepWidth,0,previewSteps*stepWidth,Size.Y),
                new Rect2(originalSteps*sourceStep,0,previewSteps*sourceStep,sourceHeight));

        var rail=new Rect2(0,-1.1f,(HeldSegment+1)*stepWidth,Size.Y+2.2f);
        DrawRect(rail,Outline,false,1.1f);
        var current=new Rect2(HeldSegment*stepWidth,0,stepWidth,Size.Y)
            .GrowIndividual(stepWidth*.09f,Size.Y*.15f,stepWidth*.09f,Size.Y*.15f);
        DrawTextureRectRegion(_preview,current,new Rect2(HeldSegment*sourceStep,0,sourceStep,sourceHeight));
        DrawRect(current,Outline,false,1.35f);
    }
}
