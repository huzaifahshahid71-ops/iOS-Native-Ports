using Godot;
using System;

public partial class SelectMessage : Wa2Button
{
  [Export]
  public Wa2Label TextLabel;
  [Export]
  public TextureRect ReadLabel;
  private NinePatchRect _mobilePanel;
  private TextureRect _mobileLeft,_mobileRight;
  public bool MobileLayout=>_mobilePanel!=null;
  public override void _Ready()
  {
    base._Ready();
    MouseEntered += OnMouseEntered;
    MouseExited += OnMouseExited;
    AuthoredHoverChanged+=active=>{
      if(MobileLayout)Modulate=active && !Disabled?new Color(2,2,2,1):Colors.White;
    };
  }
  public void OnMouseEntered()
  {
    if(MobileLayout)return;
    if (Disabled)
    {
      return;
    }
    Modulate = new Color(2.0f, 2.0f, 2.0f, 1.0f);
  }

  public void OnMouseExited()
  {
    if(MobileLayout)return;
    if (Disabled)
    {
      return;
    }
    Modulate = new Color(1.0f, 1.0f, 1.0f, 1.0f);
  }
  public void DeActive()
  {
    TextLabel.Color=new Color(0.5f,0.5f,0.5f,1.0f);
    Disabled = true;
  }
  public void Active()
  {
    TextLabel.Color=new Color(1.0f,1.0f,1.0f,1.0f);
    Disabled = false;
  }
  public void ConfigureMobile(float width,int font,int spacing)
  {
    if(_mobilePanel==null)
    {
      // Reuse both authored layers. Stretch only their quiet center spans;
      // preserve the endpoint widths and the scanline/cap scale.
      var overlay=GetNode<TextureRect>("TextureRect");overlay.Hide();
      _mobilePanel=new NinePatchRect {Texture=TextureNormal,MouseFilter=MouseFilterEnum.Ignore,
        PatchMarginTop=12,PatchMarginBottom=12};
      var ends=(AtlasTexture)overlay.Texture;
      TextureRect Ornament(float x,float width)=>new() {Texture=new AtlasTexture {Atlas=ends.Atlas,
        Region=new Rect2(ends.Region.Position+new Vector2(x,0),new Vector2(width,72))},
        MouseFilter=MouseFilterEnum.Ignore,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,
        StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,SelfModulate=new Color(1.5f,1.5f,1.5f,1)};
      _mobileLeft=Ornament(0,104);_mobileRight=Ornament(656,128);
      AddChild(_mobilePanel);MoveChild(_mobilePanel,0);
      AddChild(_mobileLeft);MoveChild(_mobileLeft,1);AddChild(_mobileRight);MoveChild(_mobileRight,2);
      IgnoreTextureSize=true;FocusMode=FocusModeEnum.None;MouseFilter=MouseFilterEnum.Stop;
      SelfModulate=new Color(1,1,1,0);TextLabel.SelfModulate=ReadLabel.SelfModulate=Colors.White;
      TextLabel.MaxLines=1000;ReadLabel.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
      ReadLabel.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;ReadLabel.MouseFilter=MouseFilterEnum.Ignore;
    }
    float scale=Math.Min(.75f,width/784f);
    float markerSize=Mathf.Clamp(32*scale,16,24);
    float markerX=104*scale+3, left=markerX+markerSize+7;
    float right=Math.Max(36,128*scale+8);
    TextLabel.FontSize=font;TextLabel.ParagraphSpacing=spacing;
    TextLabel.PixelWidth=Math.Max(1,(int)(width-left-right));
    TextLabel.MaxChars=Math.Max(1,TextLabel.PixelWidth/font);TextLabel.Update(-1);
    float height=Math.Max(48,TextLabel.TextBounds.End.Y+24);
    CustomMinimumSize=new Vector2(width,height);Size=CustomMinimumSize;
    TextLabel.Position=new Vector2(left,(height-TextLabel.TextBounds.End.Y)/2);
    ReadLabel.Position=new Vector2(markerX,(height-markerSize)/2);ReadLabel.Size=Vector2.One*markerSize;
    _mobilePanel.Scale=Vector2.One*scale;_mobilePanel.Size=Size/scale;
    _mobileLeft.Size=new Vector2(104,72)*scale;_mobileRight.Size=new Vector2(128,72)*scale;
    _mobileLeft.Position=new Vector2(0,(height-_mobileLeft.Size.Y)/2);
    _mobileRight.Position=new Vector2(width-_mobileRight.Size.X,(height-_mobileRight.Size.Y)/2);
  }
}
