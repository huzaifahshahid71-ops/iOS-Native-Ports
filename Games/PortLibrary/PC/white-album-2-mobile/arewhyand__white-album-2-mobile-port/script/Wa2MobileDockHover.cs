// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class Wa2MobileDock
{
    private Wa2Button _hoverButton,_originalHover;
    private TextureRect _hoverCaption,_quickBadge;
    private Wa2MenuSmallCaps _drawerCaption;
    private AtlasTexture _hoverInk,_quickInk;
    private readonly Rect2[] _captionRegions=new Rect2[11];
    private Wa2QuickSaveCard _quickPreview;
    private float _hoverAge;
    private const float QuickCardFadeSeconds=.32f;

    private void InitializeOriginalHover()
    {
        var atlas=Wa2Resource.GetTgaImage("sys_00011.tga");
        using var pixels=atlas.GetImage();
        for(int row=0;row<_captionRegions.Length;row++)
        {
            int left=Wa2MenuText.Japanese?0:112;
            var cell=new Rect2I(left,row*16,208-left,16);
            using var ink=pixels.GetRegion(cell);
            var bounds=ink.GetUsedRect();
            _captionRegions[row]=bounds.HasArea()?new Rect2(cell.Position+bounds.Position,bounds.Size):cell;
        }
        _hoverInk=new AtlasTexture {Atlas=atlas,FilterClip=true};
        _quickInk=new AtlasTexture {Atlas=atlas,FilterClip=true};
        _hoverCaption=MakeHoverArt("DockActionCaption",_hoverInk,12);
        _quickBadge=MakeHoverArt("DockQuickBadge",_quickInk,12);
        _quickPreview=new Wa2QuickSaveCard {Name="DockQuickPreview",DockPreview=true,TopLevel=true,
            MouseFilter=MouseFilterEnum.Ignore,Visible=false,ZIndex=11};
        AddChild(_quickPreview);
    }

    private TextureRect MakeHoverArt(string name,Texture2D texture,int order)
    {
        var art=new TextureRect {Name=name,Texture=texture,TopLevel=true,Visible=false,ZIndex=order,
            ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore};
        AddChild(art);
        return art;
    }

    private void BindOriginalHover(Wa2Button button)
    {
        button.AuthoredHoverChanged+=active=>{
            if(active)_hoverButton=button;
            else if(_hoverButton==button)_hoverButton=null;
        };
    }

    private void BindDrawerHover()
    {
        BindOriginalHover(_drawerButton);
        _drawerCaption=new Wa2MenuSmallCaps {Name="DockDrawerCaption",FontSize=13,TopLevel=true,Visible=false,ZIndex=12};
        AddChild(_drawerCaption);
    }

    private void UpdateDrawerCaption()
    {
        if(_drawerCaption.Text==_drawerButton.AccessibilityName)return;
        _drawerCaption.Text=_drawerButton.AccessibilityName;
        _drawerCaption.Size=new Vector2(_drawerCaption.NaturalWidth+4,16);
    }

    public override void _Process(double delta)
    {
        if(_hoverCaption==null)return;
        bool active=IsVisibleInTree() && !_engine.Prefs.Placement.Editing && _footerOpacity>0 &&
            _engine.UiMgr.UiQueue.TryPeek(out var page) && page==_engine.AdvMain;
        var button=active?_hoverButton:null;
        int index=button==null?-1:Array.IndexOf(_buttons,button);
        if(button!=null && (index<0 && button!=_drawerButton || button.Disabled || !button.IsVisibleInTree()))button=null;
        if(button!=_originalHover)
        {
            bool previousQuick=_originalHover==QuickSave || _originalHover==QuickLoad;
            _originalHover=button;
            _hoverAge=0;
            if(button!=null && index is 0 or 1 && !previousQuick)_quickPreview.Refresh(_engine);
        }
        _hoverCaption.Visible=button!=null && index>=0;
        if(_drawerCaption!=null)_drawerCaption.Visible=button!=null && button==_drawerButton;
        _quickPreview.Visible=_quickBadge.Visible=button!=null && index is 0 or 1;
        if(button==null)return;

        // Keep the archive's trailing alignment and its separate quick-data badges.
        int row=index switch
        {
            6=>_engine.AutoMode?7:6,
            7=>_engine.SkipMode || _engine.Skipping?9:8,
            8=>10,
            _=>index
        };
        Control caption=index<0?_drawerCaption:_hoverCaption;
        if(index>=0)
        {
            var region=_captionRegions[row];
            if(_hoverInk.Region!=region)_hoverInk.Region=region;
            caption.Size=region.Size;
        }
        _hoverAge+=(float)delta;
        float motion=_engine.UiMgr.MobileMotionEnabled?Mathf.SmoothStep(0,1,_hoverAge/.16f):1;
        float direction=_leftHanded?1:-1;
        var dock=GetGlobalRect();
        float x=_leftHanded?dock.Position.X+6:dock.End.X-caption.Size.X-6;
        const float gap=5;
        float y=dock.Position.Y-gap-caption.Size.Y;
        bool above=y>=_safe.Position.Y;
        if(!above)y=dock.End.Y+gap;
        caption.Position=FitHoverPosition(new Vector2(x+direction*14*(1-motion),y),caption.Size);
        caption.Visible=y+caption.Size.Y<=_safe.End.Y;
        caption.Modulate=new Color(1,1,1,motion);
        if(index is 0 or 1)
        {
            float duration=QuickCardFadeSeconds*_engine.UiMgr.MobileMotionScale;
            float quickMotion=_engine.UiMgr.MobileMotionEnabled?Mathf.SmoothStep(0,1,_hoverAge/duration):1;
            PlaceQuickHover(index,dock,_hoverCaption.GetGlobalRect(),above,quickMotion);
        }
    }

    private Vector2 FitHoverPosition(Vector2 position,Vector2 size) =>
        position.Clamp(_safe.Position,_safe.Position.Max(_safe.End-size));

    private void PlaceQuickHover(int index,Rect2 dock,Rect2 caption,bool captionAbove,float motion)
    {
        float width=Math.Min(_viewport.X>_viewport.Y?218:208,_safe.Size.X*.60f);
        float scale=width/312;
        float height=48*scale;
        float x=_safe.GetCenter().X-width/2;
        const float rise=6,badgeDrop=8,gap=6;
        float badgeOffset=19*scale;
        float y=dock.Position.Y-height-gap;
        var motionBounds=new Rect2(x,y,width,height+rise);
        if(captionAbove && _hoverCaption.Visible && motionBounds.Intersects(caption))
            y=caption.Position.Y-height-rise-3;
        if(y-badgeOffset-badgeDrop<_safe.Position.Y)
        {
            float lowerEdge=!captionAbove && _hoverCaption.Visible?caption.End.Y:dock.End.Y;
            y=lowerEdge+badgeOffset+badgeDrop+gap;
        }
        _quickPreview.Visible=_quickBadge.Visible=y+height+rise<=_safe.End.Y;
        if(!_quickPreview.Visible)return;
        var size=new Vector2(width,height);
        var position=FitHoverPosition(new Vector2(x,y),size);
        _quickPreview.Size=size;
        _quickPreview.Position=position+new Vector2(0,rise*(1-motion));
        _quickPreview.Modulate=new Color(1,1,1,motion);
        _quickInk.Region=new Rect2(208,index*32,88,32);
        _quickBadge.Size=new Vector2(88,32)*scale;
        _quickBadge.Position=position+new Vector2(6*scale,-badgeOffset-badgeDrop*(1-motion));
        _quickBadge.Modulate=new Color(1,1,1,motion);
    }
}
