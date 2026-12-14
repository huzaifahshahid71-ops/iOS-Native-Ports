// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

internal partial class Wa2SettingsControllerFooter : Control
{
    internal Wa2MobileMenuFrame Frame;
    internal Wa2Button Exit;
    internal Func<Wa2ControllerAction,JoyButton> Shortcut;
    private Texture2D _confirm,_delete,_previous,_next;
    private Rect2 _confirmBounds,_deleteBounds,_previousBounds,_nextBounds;
    internal Rect2 RestoreBounds {get;private set;}
    internal float ArtworkWidth=>_confirm?.GetWidth()??0;
    internal float DeleteArtworkWidth=>_delete?.GetWidth()??0;
    private (Rect2 Confirm,Rect2 Delete,string ConfirmGlyph,string DeleteGlyph) _last;
    private (string Previous,string Next) _pagingGlyphs;

    public override void _Ready()
    {
        Name="ControllerFooterHints";ZIndex=6;MouseFilter=MouseFilterEnum.Ignore;
        var page=GetParent();
        if(page is OptionsMenu or Wa2MobileExtrasMenu or LoadSaveMenu or CGModeMenu or SceneReplayMenu or BgmModeMenu or VoiceMessageMenu)
            _confirm=Caption(Wa2MenuText.Display("CONFIRM"));
        if(page is LoadSaveMenu)_delete=Caption(Wa2MenuText.Display("DELETE"));
        if(page is OptionsMenu or LoadSaveMenu or BgmModeMenu)
        {
            _previous=Caption(Wa2MenuText.Local("PREV","前へ"));
            _next=Caption(Wa2MenuText.Local("NEXT","次へ"));
        }
    }

    private Texture2D Caption(string label)=>Wa2ControllerPrompt.DeriveFooterPrompt(Exit.TextureNormal,label);

    internal void Arrange(Wa2Button title,bool restore)
    {
        bool confirm=_confirm!=null && GetParent() is not Wa2MobileExtrasMenu {HasServiceActions:false};
        var safe=Frame.SafeArea;
        float back=Wa2ControllerPrompt.BackPromptSize(Exit.TextureNormal).X;
        float titleWidth=title?.Visible==true?title.TextureNormal.GetWidth():0;
        float defaultWidth=restore?Wa2ControllerPrompt.DefaultPromptWidth:0;
        float gap=Wa2ControllerPrompt.FooterGap;
        float previousWidth=_previous?.GetWidth()??0,nextWidth=_next?.GetWidth()??0;
        // Keep a stable scale when a focused save starts or stops offering Delete.
        float[] widths=[confirm?ArtworkWidth:0,back,previousWidth,nextWidth,DeleteArtworkWidth,titleWidth,defaultWidth];
        float units=0;
        foreach(float width in widths)if(width>0)units+=width+gap;
        const float inset=8,height=Wa2MobileMenuFrame.ControllerPromptHeight;
        float scale=Math.Min(68f/Exit.TextureNormal.GetWidth(),Math.Max(1,safe.Size.X-2*inset)/(units-gap));
        float left=safe.Position.X+inset;
        Rect2 Take(float width)
        {
            if(width<=0)return default;
            var bounds=new Rect2(left,Frame.ControllerPromptTop,width*scale,height);
            left+=(width+gap)*scale;
            return bounds;
        }

        _confirmBounds=Take(widths[0]);
        var exitBounds=Take(back);
        Exit.Position=exitBounds.Position;Exit.Size=exitBounds.Size;
        _previousBounds=Take(previousWidth);
        _nextBounds=Take(nextWidth);
        _deleteBounds=Take(DeleteArtworkWidth);
        if(titleWidth>0)
        {
            var titleBounds=Take(titleWidth);
            title.Position=titleBounds.Position;title.Size=titleBounds.Size;
        }
        RestoreBounds=Take(defaultWidth);
    }

    public override void _Process(double delta)
    {
        if(!Exit.IsVisibleInTree() || !Frame.ControllerPromptRow || !Wa2ControllerSettings.ControllerPresent)
        {
            Hide();
            return;
        }
        Show();
        var family=Wa2ControllerSettings.Family;
        string Glyph(JoyButton button)=>Wa2ControllerSettings.Glyph(family,button);
        var state=(_confirmBounds,_deleteBounds,
            _confirmBounds.HasArea() && GetParent() is not Wa2MobileExtrasMenu {HasServiceActions:false}
                ?Glyph(Shortcut(Wa2ControllerAction.Confirm)):null,
            GetParent() is LoadSaveMenu {ControllerDeleteAvailable:true}?Glyph(Shortcut(Wa2ControllerAction.Dock)):null);
        var paging=_previous==null?default:(Glyph(JoyButton.LeftShoulder),Glyph(JoyButton.RightShoulder));
        if(state==_last && paging==_pagingGlyphs)return;
        _last=state;_pagingGlyphs=paging;QueueRedraw();
    }

    public override void _Draw()
    {
        var (confirm,delete,confirmGlyph,deleteGlyph)=_last;
        if(confirmGlyph!=null)Wa2ControllerPrompt.DrawFooterPrompt(this,_confirm,confirm,confirmGlyph,Colors.White);
        if(_pagingGlyphs.Previous!=null)
        {
            Wa2ControllerPrompt.DrawFooterPrompt(this,_previous,_previousBounds,_pagingGlyphs.Previous,Colors.White);
            Wa2ControllerPrompt.DrawFooterPrompt(this,_next,_nextBounds,_pagingGlyphs.Next,Colors.White);
        }
        if(deleteGlyph!=null)Wa2ControllerPrompt.DrawFooterPrompt(this,_delete,delete,deleteGlyph,Colors.White);
    }
}

internal partial class Wa2HudControllerHints : Control
{
    internal Texture2D Frame;
    private string _mode,_confirm,_back,_restore;
    private readonly System.Collections.Generic.Dictionary<string,Texture2D> _captions=new();

    internal void SetMode(string mode,bool canRestore)
    {
        var family=Wa2ControllerSettings.Family;
        string confirm=Wa2ControllerSettings.Glyph(family,Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Confirm));
        string back=Wa2ControllerSettings.Glyph(family,Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Back));
        string restore=canRestore?Wa2ControllerSettings.Glyph(family,Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Dock)):null;
        if(_mode==mode && _confirm==confirm && _back==back && _restore==restore)return;
        _mode=mode;_confirm=confirm;_back=back;_restore=restore;
        QueueRedraw();
    }

    public override void _Ready()=>Resized+=QueueRedraw;

    public override void _Draw()
    {
        if(Frame==null || _mode==null)return;
        (string glyph,string label)[] prompts=_mode switch {
            "preview"=>[(_back,"Return to editor")],
            "move"=>[("dpad","Move"),(_confirm,"Confirm"),(_back,"Cancel")],
            "resize"=>[("dpad","Resize"),(_confirm,"Confirm"),(_back,"Cancel")],
            _ when _restore!=null=>[("dpad","Navigate"),(_confirm,"Select"),(_restore,"Default")],
            _=>[("dpad","Navigate"),(_confirm,"Select")]};
        for(int i=0;i<prompts.Length;i++)prompts[i].label=Wa2MenuText.Display(prompts[i].label);
        const float height=10,gap=5,spacing=15;
        var nativeBox=Wa2ControllerPrompt.BoxSize(20/Wa2ControllerPrompt.ArtworkHeight);
        var ink=new Color(.77f,.94f,.96f,.91f);
        float Width(Texture2D caption)=>caption.GetWidth()*height/caption.GetHeight();
        foreach(var (_,label) in prompts)
        {
            if(_captions.ContainsKey(label))continue;
            using var pixels=Wa2MenuTypography.RasterizeCapitals(label.ToUpperInvariant(),.46f);
            _captions[label]=ImageTexture.CreateFromImage(pixels);
        }
        float total=(prompts.Length-1)*spacing;
        foreach(var (_,label) in prompts)total+=nativeBox.X+gap+Width(_captions[label]);
        float scale=Math.Min(1,Size.X/total);
        var box=nativeBox*scale;
        float x=0,y=Size.Y/2;
        foreach(var (glyph,label) in prompts)
        {
            var caption=_captions[label];
            var textSize=new Vector2(Width(caption),height)*scale;
            Wa2ControllerPrompt.DrawBox(this,Frame,new Rect2(new Vector2(x,y-box.Y/2),box),glyph,ink);
            DrawTextureRect(caption,new Rect2(new Vector2(x+box.X+gap*scale,y-textSize.Y/2),textSize),false,ink);
            x+=box.X+textSize.X+(gap+spacing)*scale;
        }
    }
}

