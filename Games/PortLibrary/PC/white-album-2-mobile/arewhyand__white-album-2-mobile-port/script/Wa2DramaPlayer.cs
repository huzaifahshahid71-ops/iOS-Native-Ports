// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;
using System.IO;
using System.Security.Cryptography;

// Special Contents radio dramas are separate BGM chapter files, not VM scripts.
public partial class Wa2DramaPlayer : Control
{
    private readonly List<(int Id, int Chapter, string File)> _chapters = new();
    private readonly List<Polygon2D> _chapterMarkers = new();
    private readonly Wa2Audio _audio = new() { Name = "DramaAudio", Bus = "BGM" };
    private Label _dialogue, _lyrics, _status;
    private Wa2MobileMenuFrame _frame;
    private GpuParticles2D _snow;
    private TextureRect _logo, _guide;
    private Control _collectionTitle;
    private Control _chapterPane;
    private HBoxContainer _timeline, _controls;
    private NinePatchRect _information;
    private ScrollContainer _scroll,_captionScroll;
    private VBoxContainer _chapterButtons,_captions;
    private Wa2Button _exit;
    private Wa2MobileTouchList _touchList,_captionTouch;
    private Wa2MobileBacklogTrack _track;
    private Wa2Button _pause, _restart, _next;
    private Wa2Button _transportHover;
    private Wa2DramaTransportArt _pauseArt;
    private Tween _fade;
    private bool _opening;
    private Vector2 _viewport;
    private Rect2 _safe;
    private bool _usesMobileLayout;
    private Wa2EngineMain _game;
    private int _current = -1;
    public int Collection { get; init; } = 80;
    private Wa2Button _previous;
    private HSlider _seek;
    private Label _clock;
    private TextureRect _cover;
    private bool _scrubbing;
    private bool _seekGestureCanceled;
    private int _seekGestureRevision;
    private int _seekFeedbackSegment;
    private float _seekPressX;
    private ulong _seekHoldStarted;
    private float? _pausedPosition;
    public double PlaybackPosition=>_pausedPosition??_audio.GetPlaybackPosition();
    private double _tick;
    private int _lastSavedSecond = -1;
    private byte[] _audioHash;
    private string PositionPath => ProjectSettings.GlobalizePath(_game.SavPath+$"drama-{Collection}.position");
    public int CurrentChapter=>_current;
    private static string Local(string english,string japanese)=>Wa2GameData.Current.Language=="ja"?japanese:english;
    private static string ChapterLabel(int chapter)=>Local($"Chapter {chapter+1}",$"第{chapter+1}章");
    public Rect2 ChapterBounds=>_scroll.GetGlobalRect();
    public bool Transitioning=>_opening || IsInstanceValid(_fade) && _fade.IsRunning();

    public static bool HasAvailableAudio()=>FindChapters().Any();
    public static bool HasAvailableAudio(int id)=>FindChapters().Any(chapter=>chapter.Id==id);
    private static IEnumerable<(int Id,int Chapter,string File)> FindChapters()
    {
        for(int id=80;id<=85;id++)
            for(int chapter=0;chapter<26;chapter++)
            {
                string file=$"bgm_{id:D3}_{(char)('a'+chapter)}.ogg";
                if(chapter==0 && Wa2Resource.FileDic.ContainsKey($"bgm_{id:D3}.ogg"))file=$"bgm_{id:D3}.ogg";
                if(!Wa2Resource.FileDic.ContainsKey(file))continue;
                yield return (id,chapter,file);
            }
    }

    public override void _Ready()
    {
        Name = "DramaPlayer";
        _game=Wa2EngineMain.Engine;
        Theme = new Theme { DefaultFont=Wa2EditionTypeface.Current };
        SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        var background=Wa2SpecialMenu.Artwork(this,Wa2Resource.GetTgaImage("bg_voicedrama.tga"),TextureRect.StretchModeEnum.KeepAspectCovered);
        background.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        _snow=(GpuParticles2D)_game.UiMgr.TitleMenu.GetNode<GpuParticles2D>("GPUParticles2D").Duplicate();
        _snow.Name="DramaSnow";_snow.Preprocess=1.5;_snow.Visible=_snow.Emitting=false;AddChild(_snow);
        bool english=Wa2GameData.Current.Language=="en";
        var header=EditionArt("4000");
        _frame=new Wa2MobileMenuFrame {MouseFilter=MouseFilterEnum.Ignore,TextureFilter=TextureFilterEnum.Linear,
            Header=english?EnglishHeader(header):header,Footer=Wa2Resource.GetTgaImage("sys_09000.tga")};
        AddChild(_frame);
        var logo=EditionArt("4010");
        _logo=Wa2SpecialMenu.Artwork(this,new AtlasTexture {Atlas=logo,Region=new Rect2(0,44,304,99)});
        var guide=EditionArt("4021");
        _guide=Wa2SpecialMenu.Artwork(this,english?null:guide);
        if(english)
        {
            // The supplied English guide keeps the Japanese command above its English section rule.
            var rule=Wa2SpecialMenu.Artwork(_guide,Wa2SpecialMenu.Region(guide,20,288,20));
            rule.AnchorRight=rule.AnchorBottom=1;
            rule.AnchorTop=.60f;
            var command=MenuCaption("Play a voice drama",19);
            command.Name="PlaybackGuide";
            command.UseCaptionInk=false;
            command.Tint=new Color(.89f,.97f,1);
            _guide.AddChild(command);
            command.AnchorRight=1;
            command.AnchorBottom=.60f;
        }
        var cover=Wa2Resource.GetTgaImage($"vd{Collection-79:D2}.tga");
        _cover=Wa2SpecialMenu.Artwork(this,CenterArtwork(cover,new Rect2I(Vector2I.Zero,(Vector2I)cover.GetSize())));
        _cover.Name="Cover";
        bool japanese=Wa2GameData.Current.Language=="ja";
        var titles=japanese?Wa2Resource.GetTgaImage("vd_title.tga"):null;
        if(titles!=null)
        {
            int height=titles.GetHeight()/6;
            _collectionTitle=Wa2SpecialMenu.Artwork(this,CenterArtwork(titles,new Rect2I(0,(Collection-80)*height,titles.GetWidth(),height)));
        }
        else
        {
            _collectionTitle=MenuCaption(Wa2SpecialMenu.DramaTitle(Collection),19);AddChild(_collectionTitle);
        }
        _chapterPane=new Control();AddChild(_chapterPane);
        _scroll=new ScrollContainer {Name="DramaChapters",SizeFlagsHorizontal=SizeFlags.ExpandFill,SizeFlagsVertical=SizeFlags.ExpandFill,
            HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever};
        _chapterPane.AddChild(_scroll);
        _chapterButtons=new VBoxContainer {SizeFlagsHorizontal=SizeFlags.ExpandFill};_chapterButtons.AddThemeConstantOverride("separation",0);
        _scroll.AddChild(_chapterButtons);
        var plate=Wa2Resource.GetTgaImage("sys_04100.tga");
        var tracks=japanese?Wa2Resource.GetTgaImage("sys_04101.tga"):null;
        // The original Japanese sheet has one 24-pixel caption for each audio file,
        // in collection order. English editions instead refer to external PC folders.
        int[] firstRows={0,7,12,16,17,19};
        var sound=Wa2Resource.GetSeStream(9212);
        _chapters.AddRange(FindChapters().Where(c=>c.Id==Collection));
        for(int i=0;i<_chapters.Count;i++)
        {
            int index=i;
            var chapter=_chapters[i].Chapter;
            var button=new Wa2Button {Name=$"Drama{Collection}Chapter{chapter}",AccessibilityName=ChapterLabel(chapter),ClickStream=sound,
                CustomMinimumSize=new Vector2(44,44),IgnoreTextureSize=true,
                ActionMode=BaseButton.ActionModeEnum.Release,SizeFlagsHorizontal=SizeFlags.ExpandFill};
            _chapterButtons.AddChild(button);
            var strip=Wa2SpecialMenu.Artwork(button,Wa2SpecialMenu.Region(plate,32,400,32),TextureRect.StretchModeEnum.Scale);
            var active=Wa2SpecialMenu.Region(plate,64,400,32);
            var idle=strip.Texture;
            // A small marker identifies playback independently of touch feedback.
            var marker=new Polygon2D {Name="CurrentChapterMarker",Visible=false,
                Polygon=[new(0,-5),new(8,0),new(0,5)],Color=new Color(.68f,.94f,.94f)};
            button.AddChild(marker);_chapterMarkers.Add(marker);
            void EndPress()
            {
                strip.Texture=idle;
                marker.Visible=_current==index;
            }
            void Highlight(bool highlighted)
            {
                if(highlighted){strip.Texture=active;marker.Hide();}
                else EndPress();
            }
            button.AuthoredHoverChanged+=Highlight;
            Control ink;
            int row=firstRows[Collection-80]+chapter;
            if(tracks!=null && (row+1)*24<=tracks.GetHeight())
                ink=Wa2SpecialMenu.Artwork(button,Wa2SpecialMenu.Region(tracks,row*24,344,24),TextureRect.StretchModeEnum.KeepAspectCentered);
            else {ink=MenuCaption(ChapterLabel(chapter),18);button.AddChild(ink);}
            void FitRow()
            {
                strip.Size=new Vector2(button.Size.X,Math.Min(30,button.Size.Y));strip.Position=new Vector2(0,(button.Size.Y-strip.Size.Y)/2);
                marker.Position=new Vector2(18,button.Size.Y/2);
                ink.Position=new Vector2(16,0);ink.Size=new Vector2(Math.Max(1,button.Size.X-32),button.Size.Y);
            }
            button.Resized+=FitRow;FitRow();
            button.Pressed+=()=>PlayChapter(index);
        }
        _track=new Wa2MobileBacklogTrack {Bar=_scroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga"),
            Active=()=>CanInteract() && !_scrubbing};
        _chapterPane.AddChild(_track);
        void FitChapters()
        {
            var area=new Rect2(Vector2.Zero,_chapterPane.Size);
            // Wide screens keep a deliberately split chapter-and-cover
            // composition. Leave the rail outside that column's button row.
            var column=_viewport.Y>_viewport.X?Wa2MenuColumn.Fit(area,area.Size.X-60)
                :new Wa2MenuColumn(0,Math.Max(1,area.Size.X-30),30);
            Place(_scroll,column.Left,0,column.Width,area.Size.Y);
            column.PlaceTrack(_track,0,area.Size.Y);
        }
        _chapterPane.Resized+=FitChapters;
        void AlignChapters()
        {
            bool scrolling=_track.Bar.MaxValue>_track.Bar.Page+1;
            _track.Visible=scrolling;
            _track.QueueRedraw();
        }
        _track.Bar.Changed+=AlignChapters;
        _track.Bar.ValueChanged+=_=>_track.QueueRedraw();
        AlignChapters();
        _touchList=new Wa2MobileTouchList {Scroll=_scroll,Buttons=()=>_chapterButtons.GetChildren().OfType<Wa2Button>().ToArray(),
            Active=CanInteract,ScrollBlocked=()=>_scrubbing,
            ScrollGestureChanged=_track.SetScrollInteraction,ScrollAttempt=_track.FlashScrollIndicator};
        AddChild(_touchList);_track.UserInteraction=_touchList.CancelLayoutRestore;
        _track.GripChanged=_touchList.SetScrollbarGrip;
        var information=EditionArt("4030");
        _information=new NinePatchRect {Texture=InformationArtwork(information,english),PatchMarginLeft=205,PatchMarginRight=42,
            PatchMarginTop=34,PatchMarginBottom=10,MouseFilter=MouseFilterEnum.Ignore};AddChild(_information);
        _captionScroll=new ScrollContainer {HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,VerticalScrollMode=ScrollContainer.ScrollMode.Auto};
        AddChild(_captionScroll);
        var captionBar=_captionScroll.GetVScrollBar();
        var captionFade=new Wa2MobileBacklogTrack {Bar=captionBar,Indicator=captionBar,MouseFilter=MouseFilterEnum.Ignore,
            Active=()=>CanInteract() && !_scrubbing};
        AddChild(captionFade);
        _captionTouch=new Wa2MobileTouchList {Scroll=_captionScroll,Active=CanInteract,ScrollBlocked=()=>_scrubbing,
            ScrollGestureChanged=captionFade.SetScrollInteraction,ScrollAttempt=captionFade.FlashScrollIndicator};
        AddChild(_captionTouch);
        _captions=new VBoxContainer {SizeFlagsHorizontal=SizeFlags.ExpandFill};_captions.AddThemeConstantOverride("separation",2);_captionScroll.AddChild(_captions);
        _status=Caption();_status.Text="";_captions.AddChild(_status);
        _dialogue=Caption();_dialogue.Name="DramaCaption";_captions.AddChild(_dialogue);_dialogue.Hide();
        _lyrics=Caption();_lyrics.Name="SongCaption";_lyrics.AddThemeColorOverride("font_color",new Color(.65f,.89f,1));_captions.AddChild(_lyrics);_lyrics.Hide();
        _timeline=new HBoxContainer();AddChild(_timeline);
        _clock=Caption();_clock.Name="PlaybackTime";_clock.SizeFlagsHorizontal=SizeFlags.ShrinkCenter;_timeline.AddChild(_clock);
        _clock.AutowrapMode=TextServer.AutowrapMode.Off;
        _clock.AddThemeFontSizeOverride("font_size",15);
        _seek=new HSlider {Name="Seek",AccessibilityName=Local("Playback position","再生位置"),Step=.25,
            CustomMinimumSize=new Vector2(0,44),SizeFlagsHorizontal=SizeFlags.ExpandFill,Editable=false};
        _timeline.AddChild(_seek);
        StyleBoxFlat Rail(Color color)=>new() { BgColor=color,ContentMarginTop=2,ContentMarginBottom=2 };
        _seek.AddThemeStyleboxOverride("slider",Rail(new Color(.065f,.22f,.25f)));
        _seek.AddThemeStyleboxOverride("grabber_area",Rail(new Color(.31f,.78f,.81f)));
        _seek.AddThemeStyleboxOverride("grabber_area_highlight",Rail(new Color(.65f,.93f,.94f)));
        _seek.DragStarted+=StartSeekGesture;
        _seek.DragEnded+=EndSeekGesture;
        _seek.ValueChanged+=SeekValueChanged;
        _controls=new HBoxContainer {Alignment=BoxContainer.AlignmentMode.Center};AddChild(_controls);
        _controls.AddThemeConstantOverride("separation",6);
        Wa2Button Transport(string name,string title,Wa2DramaTransportArt.Symbol symbol,Action action)
        {
            var button=new Wa2Button {Name=name,AccessibilityName=title,IgnoreTextureSize=true,ClickStream=sound,
                CustomMinimumSize=new Vector2(48,44),ActionMode=BaseButton.ActionModeEnum.Release};
            _controls.AddChild(button);
            var ink=new Wa2DramaTransportArt {Button=button,Glyph=symbol,PlateHeight=29,MouseFilter=MouseFilterEnum.Ignore,
                Base=Wa2Resource.GetTgaImage("sys_03100.tga"),Active=Wa2Resource.GetTgaImage("sys_03201.tga")};
            button.AddChild(ink);
            if(symbol==Wa2DramaTransportArt.Symbol.Pause)_pauseArt=ink;
            button.AuthoredHoverChanged+=active=>{
                if(active)_transportHover=button;
                else if(_transportHover==button)_transportHover=null;
                RefreshPlaybackStatus();
            };
            button.Pressed+=()=>{if(CanInteract())action();};
            return button;
        }
        _previous=Transport("PreviousDrama",Local("Previous chapter","前の章へ"),Wa2DramaTransportArt.Symbol.Previous,()=>PlayChapter(_current-1));
        _pause=Transport("PauseDrama",Local("Pause","一時停止"),Wa2DramaTransportArt.Symbol.Pause,TogglePause);
        _restart=Transport("RestartDrama",Local("Restart chapter","章の最初から"),Wa2DramaTransportArt.Symbol.Restart,()=>PlayChapter(_current));
        _next=Transport("NextDrama",Local("Next chapter","次の章へ"),Wa2DramaTransportArt.Symbol.Next,PlayNext);
        var exitSheet=Wa2Resource.GetTgaImage("sys_09100.tga");
        var exitIdle=Wa2SpecialMenu.Region(exitSheet,0,56,24);
        _exit=new Wa2Button {Name="BackDrama",AccessibilityName=Local("Exit","戻る"),IgnoreTextureSize=true,
            StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,ActionMode=BaseButton.ActionModeEnum.Release,
            TextureNormal=exitIdle,HoverArtwork=exitIdle,
            TexturePressed=Wa2SpecialMenu.Region(exitSheet,48,56,24),ClickStream=Wa2Resource.GetSeStream(8905)};
        AddChild(_exit);_exit.Pressed+=Close;
        Wa2ControllerPrompt.Attach(_exit,Wa2ControllerAction.Back,backCaption:true,enabled:()=>_usesMobileLayout);
        LayoutViewport(new Vector2(1280,720),new Rect2(0,0,1280,720));
        AddChild(_audio); _audio.Finished += OnAudioFinished;
        RefreshTransport();UpdateCaptionSpace();
        VisibilityChanged+=()=>{
            if(IsVisibleInTree())return;
            _opening=false;
            _fade?.Kill();_fade=null;
            SavePosition();
            StopPlayback();
        };
        Hide();
    }

    // Some source cells have uneven transparent margins. Center the visible
    // illustration and title while retaining every painted pixel and its aspect.
    private static Texture2D CenterArtwork(Texture2D atlas,Rect2I cell)
    {
        using var image=atlas.GetImage();
        using var content=image.GetRegion(cell);
        var ink=content.GetUsedRect();
        if(!ink.HasArea())return new AtlasTexture {Atlas=atlas,Region=cell};
        return new AtlasTexture {Atlas=atlas,Region=new Rect2I(cell.Position+ink.Position,ink.Size)};
    }

    private static Label Caption()
    {
        var label=new Label {AutowrapMode=TextServer.AutowrapMode.WordSmart,SizeFlagsHorizontal=SizeFlags.ExpandFill,
            HorizontalAlignment=HorizontalAlignment.Center,VerticalAlignment=VerticalAlignment.Center};
        label.AddThemeFontOverride("font",Wa2EditionTypeface.Current);
        label.AddThemeFontSizeOverride("font_size",18);
        label.TextureFilter=TextureFilterEnum.Linear;
        return label;
    }

    private static Wa2MenuSmallCaps MenuCaption(string text,int size)=>new() {
        Text=text,FontSize=size,Typeface=Wa2EditionTypeface.Current,Centered=true,TextureFilter=TextureFilterEnum.Linear
    };

    private static Texture2D EditionArt(string number)
    {
        if(Wa2GameData.Current.Language=="en" && Wa2Resource.GetTgaImage($"sys_e{number}.tga") is {} translated)return translated;
        return Wa2Resource.GetTgaImage($"sys_0{number}.tga");
    }

    // Both English editions bake a second, Japanese phonetic reading into
    // the same header as the English wordmark. Keep the wordmark and ribbon.
    private static Texture2D EnglishHeader(Texture2D source)
    {
        using var image=source.GetImage();
        if(image.GetWidth()!=1280 || image.GetHeight()!=40)return source;
        for(int y=13;y<=29;y++)
        {
            const int left=195,right=275;
            var before=image.GetPixel(left,y);
            var after=image.GetPixel(right,y);
            for(int x=left+1;x<right;x++)image.SetPixel(x,y,before.Lerp(after,(float)(x-left)/(right-left)));
        }
        return ImageTexture.CreateFromImage(image);
    }

    private static Texture2D InformationArtwork(Texture2D source,bool english)
    {
        using var image=source.GetImage();
        if(image.GetWidth()!=1040 || image.GetHeight()!=56)return source;
        if(english)
        {
            // Both English words use one serif caption at its authored size.
            using var caption=GD.Load<Texture2D>("res://assets/ui_fonts/playback_information.png").GetImage();
            var background=image.GetPixel(46,20);
            var ink=background;
            for(int x=113;x<200;x++)
            {
                var sample=image.GetPixel(x,11);
                if(sample.B>ink.B)ink=sample;
            }
            image.FillRect(new Rect2I(52,6,56,2),background);
            for(int y=0;y<caption.GetHeight();y++)
                for(int x=0;x<caption.GetWidth();x++)
                    image.SetPixel(47+x,8+y,background.Lerp(ink,caption.GetPixel(x,y).A));
        }
        // Continue the original two-pixel rule into the right edge of the bar.
        // Japanese lettering has ink on row 7, so preserve that ink under the rule.
        var rule=image.GetPixel(120,6);
        image.FillRect(new Rect2I(40,6,73,1),rule);
        for(int x=40;x<113;x++)
            if(image.GetPixel(x,7)==image.GetPixel(40,9))image.SetPixel(x,7,rule);
        return ImageTexture.CreateFromImage(image);
    }

    public void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        _usesMobileLayout=true;
        LayoutViewport(viewport,safe);
    }

    private void LayoutViewport(Vector2 viewport,Rect2 safe)
    {
        if(_viewport==viewport && _safe==safe &&
            _frame.LeftHandedFooter==(_usesMobileLayout && Wa2MobileMenuFrame.LeftHandedControls))return;
        CancelSeekGesture();
        _touchList.PreserveVerticalPosition(_chapterButtons);_track.ReleaseGrip();
        foreach(var button in FindChildren("*","TextureButton",true,false).OfType<Wa2Button>())button.CancelHeldPhonePress();
        _viewport=viewport;_safe=safe;
        TopLevel=true;SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);Position=Vector2.Zero;Size=viewport;
        TitleMenu.LayoutTitleSnow(_snow,viewport);
        _frame.Size=viewport;_frame.SafeArea=safe;_frame.LeafCenter=viewport.X/2;_frame.QueueRedraw();
        UpdateCaptionSpace();
    }

    private static void Place(Control c,float x,float y,float width,float height)
    {
        c.Position=new Vector2(x,y);c.Size=new Vector2(Math.Max(1,width),Math.Max(1,height));
    }
    private void UpdateCaptionSpace()
    {
        if(_viewport.X<=0)return;
        var safe=_frame.ContentArea;
        bool portrait=_viewport.Y>_viewport.X, playing=_current>=0;
        float margin=Math.Clamp(safe.Size.X*.03f,10,30), left=safe.Position.X+margin, width=safe.Size.X-2*margin;
        _frame.ControllerPromptRow=_usesMobileLayout && Wa2ControllerSettings.ControllerFooter;
        _frame.LeftHandedFooter=_usesMobileLayout && Wa2MobileMenuFrame.LeftHandedControls;
        _frame.QueueRedraw();
        float top=_frame.BodyTop+4, bottom=_viewport.Y-_frame.FooterHeight;
        float usable=Math.Max(160,bottom-top);
        float guideHeight=Wa2GameData.Current.Language=="en"?Math.Clamp(usable*.075f,34,40):Math.Clamp(usable*.075f,24,38);
        float guideY=bottom-guideHeight-4;
        Place(_guide,left,guideY,width,guideHeight);
        if(_frame.ControllerPromptRow)
        {
            float backWidth=Wa2ControllerPrompt.BackPromptSize(_exit.TextureNormal).X*68/_exit.TextureNormal.GetWidth();
            Place(_exit,_safe.Position.X+8,_frame.ControllerPromptTop,backWidth,Wa2MobileMenuFrame.ControllerPromptHeight);
        }
        else
        {
            var exit=_frame.FooterPosition(new Vector2(safe.End.X-74,_safe.End.Y-44),68);
            Place(_exit,exit.X,exit.Y,68,44);
        }
        _controls.Visible=_timeline.Visible=_captionScroll.Visible=playing;
        float infoWidth=width*(portrait?.98f:.90f),infoX=left+(width-infoWidth)/2;
        float infoHeight=playing?Math.Clamp(usable*(portrait?.25f:.26f),52,162):Math.Clamp(usable*.085f,32,55);
        float controlsHeight=playing?(portrait?88:44):0;
        float infoY=guideY-controlsHeight-infoHeight-4;
        const float chromeScale=.8f;
        _information.Scale=Vector2.One*chromeScale;
        Place(_information,infoX,infoY,infoWidth/chromeScale,infoHeight/chromeScale);
        if(playing)
        {
            const float textInset=25;
            Place(_captionScroll,infoX+10,infoY+textInset,infoWidth-20,infoHeight-textInset-3);
            float transportWidth=portrait?width:_controls.GetCombinedMinimumSize().X;
            float railWidth=portrait?width:width-transportWidth-8;
            Place(_timeline,left,infoY+infoHeight,railWidth,44);
            Place(_controls,portrait?left:left+railWidth+8,infoY+infoHeight+(portrait?44:0),transportWidth,44);
        }
        if(portrait)
        {
            float area=infoY-top-7, logoHeight=Math.Clamp(area*.10f,32,62);
            float coverHeight=Math.Clamp(area*.39f,55,240), nameHeight=Math.Clamp(area*.08f,32,52);
            Place(_logo,left,top,width,logoHeight);
            Place(_cover,left,top+logoHeight,width,coverHeight);
            Place(_collectionTitle,left,top+logoHeight+coverHeight+(nameHeight-28)/2,width,28);
            float listY=top+logoHeight+coverHeight+nameHeight;
            float listWidth=Math.Min(width*.91f,408);
            Place(_chapterPane,left+(width-listWidth)/2,listY,listWidth,Math.Min(_chapters.Count*44,infoY-listY-10));
        }
        else
        {
            float area=infoY-top-10,listWidth=width*.39f,logoHeight=Math.Clamp(area*.19f,30,64);
            float nameHeight=Math.Clamp(area*.13f,24,40);
            // Put the title with the cover when it would cost a full chapter
            // row in short landscape viewports.
            bool titleUnderCover=area-logoHeight-nameHeight<88;
            float coverX=left+width*.46f,coverWidth=width*.49f;
            float titleY=top+area-nameHeight;
            Place(_logo,left,top,listWidth,logoHeight);
            Place(_chapterPane,left,top+logoHeight,listWidth,area-logoHeight-(titleUnderCover?0:nameHeight));
            Place(_collectionTitle,titleUnderCover?coverX:left,titleY,titleUnderCover?coverWidth:listWidth,nameHeight);
            Place(_cover,coverX,top+area*.07f,coverWidth,
                titleUnderCover?titleY-top-area*.07f-3:area*.86f);
        }
    }
    private bool IsActivePage()=>IsVisibleInTree() && _game.UiMgr.UiQueue.TryPeek(out var top) && top==this;
    private bool CanInteract()=>IsActivePage() && !Transitioning && !_game.UiMgr.Transition.Busy;
    private void FadeTo(float alpha,Action complete=null)
    {
        var ui=_game.UiMgr;
        if(!_usesMobileLayout || !ui.MobileMotionEnabled){Modulate=new Color(1,1,1,alpha);complete?.Invoke();return;}
        var buttons=FindChildren("*","TextureButton",true,false).OfType<Wa2Button>().ToArray();
        foreach(var button in buttons){button.CancelHeldPhonePress();button.MouseFilter=MouseFilterEnum.Ignore;}
        _fade=CreateTween();
        _fade.TweenProperty(this,"modulate:a",alpha,.3*ui.MobileMotionScale);
        _fade.TweenCallback(Callable.From(()=>{
            _fade=null;
            foreach(var button in buttons)button.MouseFilter=MouseFilterEnum.Stop;
            complete?.Invoke();
        }));
    }
    public async void Open()
    {
        _game.SoundMgr.SetSpecialMenuMusic(false);
        _game.UiMgr.UiQueue.Push(this);
        _opening=true;
        Modulate=new Color(1,1,1,0);
        RestorePosition();
        Show();
        if(_current>=0)
        {
            // Let the chapter list and scrollbar settle while the restored
            // player is still invisible, then reveal its selected chapter.
            var tree=GetTree();
            await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
            await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
            if(!IsInstanceValid(this) || !IsActivePage())return;
            _scroll.EnsureControlVisible(_chapterButtons.GetChild<Wa2Button>(_current));
        }
        _opening=false;
        FadeTo(1);
    }

    public void PlayChapter(int index)
    {
        if(CanInteract())PlayChapterAt(index,null);
    }
    private void PlayChapterAt(int index, byte[] saved)
    {
        if (index < 0 || index >= _chapters.Count) return;
        var chapter = _chapters[index];
        // Decode before replacing the current track so failure leaves playback intact.
        var data = Wa2Resource.LoadFileBuffer(chapter.File);
        var stream = data == null ? null : AudioStreamOggVorbis.LoadFromBuffer(data);
        if (stream == null)
        {
            _status.Text = Local("Could not open this audio chapter.","この章の音声を開けませんでした。");
            return;
        }
        var hash=SHA256.HashData(data);
        bool restore=saved!=null;
        if(restore && !saved.AsSpan(9,32).SequenceEqual(hash))return;
        CancelSeekGesture();
        _audio.StreamPaused = false;
        _audio.StopStream(0);
        _audio.Stream = stream;
        // BGM and Master gains are already applied by the shared mixer.
        _audio.SetVolume(256, 0);
        _audioHash=hash;
        int seconds=restore?BitConverter.ToInt32(saved,5):0;
        float duration=(float)stream.GetLength();
        float start=Math.Clamp(seconds,0,Math.Max(0,duration-.1f));
        _pausedPosition=restore?start:null;
        if(_current>=0)_chapterMarkers[_current].Hide();
        _current=index;
        _chapterMarkers[_current].Show();
        _audio.Play(start);
        _audio.StreamPaused=restore;
        _lastSavedSecond=-1;
        _seek.SetValueNoSignal(0);
        _seek.MaxValue=Math.Max(.25,duration);
        UpdateTime();
        var selected=_chapterButtons.GetChild<Wa2Button>(index);
        _game.SubtitleMgr.ListenDrama(chapter.Id, chapter.Chapter, data, _audio, _dialogue, _lyrics,
            () => PlaybackPosition);
        UpdateCaptionSpace();
        RefreshTransport();
        _touchList.CancelLayoutRestore();
        if(IsVisibleInTree())_scroll.EnsureControlVisible(selected);
    }

    public void TogglePause()
    {
        if(!CanInteract() || _current<0 || (!_audio.Playing && !_audio.StreamPaused))return;
        if(_audio.StreamPaused)
        {
            float position=(float)PlaybackPosition;
            _audio.StreamPaused=false;
            _audio.Play(position);
            _pausedPosition=null;
        }
        else
        {
            _pausedPosition=_audio.GetPlaybackPosition();
            _audio.StreamPaused=true;
        }
        RefreshTransport();
        SavePosition();
    }

    private bool HasNext()=>_current>=0 && _current+1<_chapters.Count && _chapters[_current+1].Id==_chapters[_current].Id;
    private void PlayNext(){if(HasNext())PlayChapter(_current+1);}
    private void RefreshTransport()
    {
        bool paused=_audio.StreamPaused;
        _pause.Disabled=!_audio.Playing && !paused;
        _seek.Editable=!_pause.Disabled;
        _previous.Disabled=_current<1;
        _restart.Disabled=_current<0;
        _next.Disabled=!HasNext();
        string action=paused?Local("Resume","再開"):Local("Pause","一時停止");
        _pause.AccessibilityName=action;
        _pauseArt.Glyph=paused?Wa2DramaTransportArt.Symbol.Play:Wa2DramaTransportArt.Symbol.Pause;
        _pauseArt.QueueRedraw();
        foreach(var button in new[]{_previous,_pause,_restart,_next})button.Modulate=button.Disabled?new Color(.47f,.63f,.66f):Colors.White;
        RefreshPlaybackStatus();
    }

    private void RefreshPlaybackStatus()
    {
        if(_current<0)return;
        if(_transportHover is {Disabled:false} target)
        {
            _status.Text=target.AccessibilityName;
            return;
        }
        var chapter=_chapters[_current];
        string state=_audio.StreamPaused?Local("Paused","一時停止"): _audio.Playing?Local("Playing","再生中"):Local("Finished","再生終了");
        _status.Text=$"{state} · {ChapterLabel(chapter.Chapter)}";
        if(!_pause.Disabled && Wa2GameData.Current.Language is ("zh-Hans" or "en") && !_dialogue.Visible)
            _status.Text+="\nNo captions supplied for this chapter";
    }
    private void OnAudioFinished()
    {
        if(!CanInteract())return;
        _pause.CancelHeldPhonePress();_restart.CancelHeldPhonePress();_next.CancelHeldPhonePress();
        if(HasNext()){PlayNext();return;}
        CancelSeekGesture();
        SavePosition(0);
        _clock.Text=TimeLabel(_audio.Stream.GetLength())+"    /    −0:00";
        _seek.SetValueNoSignal(_seek.MaxValue);
        StopPlayback();
        _dialogue.Hide();_lyrics.Hide();UpdateCaptionSpace();
        RefreshTransport();
    }

    public void Close()
    {
        if(!CanInteract())return;
        CancelSeekGesture();
        FadeTo(0,()=>{
            if(!IsActivePage()){Modulate=Colors.White;return;}
            _game.UiMgr.ReturnScene();
            if (_game.UiMgr.UiQueue.TryPeek(out var parent) && parent == _game.UiMgr.SpecialCatalog)
                _game.SoundMgr.SetSpecialMenuMusic(true);
            QueueFree();
        });
    }

    private async void StartSeekGesture()
    {
        _scrubbing=true;
        _touchList.CancelGesture();
        _captionTouch.CancelGesture();
        _track.ReleaseGrip();
        _seekGestureCanceled=false;
        _seekFeedbackSegment=-1;
        _seekPressX=_seek.GetLocalMousePosition().X;
        _seekHoldStarted=Time.GetTicksMsec();
        int revision=++_seekGestureRevision;
        if(!_usesMobileLayout)return;
        await ToSignal(GetTree().CreateTimer(Wa2Haptics.HoldDelaySeconds,ignoreTimeScale:true),SceneTreeTimer.SignalName.Timeout);
        if(IsInstanceValid(this) && revision==_seekGestureRevision && _scrubbing &&
            _seekFeedbackSegment<0 && CanInteract() && _seek.Editable)Wa2Haptics.Hold();
    }

    private void SeekValueChanged(double value)
    {
        if(_seekGestureCanceled)
        {
            UpdateTime();
            return;
        }
        if(!_scrubbing)
        {
            SeekTo(value);
            return;
        }
        if(!_usesMobileLayout || !CanInteract() || !_seek.Editable || !Wa2Haptics.HasHeldSince(_seekHoldStarted) ||
            Math.Abs(_seek.GetLocalMousePosition().X-_seekPressX)<Wa2Haptics.HoldSlop && _seekFeedbackSegment<0)return;
        // Use positions across the track. A long chapter would otherwise
        // try to vibrate for every quarter-second crossed during a scrub.
        int segment=Math.Min(19,(int)(_seek.Ratio*20));
        if(segment==_seekFeedbackSegment)return;
        _seekFeedbackSegment=segment;
        Wa2Haptics.Adjust();
    }

    private void EndSeekGesture(bool changed)
    {
        bool commit=_scrubbing && !_seekGestureCanceled && changed && _seek.Editable && CanInteract();
        _scrubbing=false;
        _seekGestureCanceled=false;
        _seekGestureRevision++;
        if(commit)SeekTo(_seek.Value);else UpdateTime();
    }

    private void CancelSeekGesture()
    {
        if(!_scrubbing)return;
        _scrubbing=false;
        _seekGestureCanceled=true;
        _seekGestureRevision++;
        UpdateTime();
    }

    public void SeekTo(double seconds)
    {
        if(!CanInteract() || _current<0 || _audio.Stream==null || !double.IsFinite(seconds))return;
        float time=(float)Math.Clamp(seconds,0,Math.Max(0,_audio.Stream.GetLength()-.05));
        if(_audio.StreamPaused)_pausedPosition=time;
        else _audio.Seek(time);
        UpdateTime();
        SavePosition((int)time);
    }

    private static string TimeLabel(double seconds)
    {
        var time=TimeSpan.FromSeconds(Math.Max(0,seconds));
        return $"{(int)time.TotalMinutes}:{time.Seconds:00}";
    }

    private void UpdateTime()
    {
        if(_audio.Stream==null)return;
        double elapsed=PlaybackPosition;
        if(!_scrubbing)_seek.SetValueNoSignal(elapsed);
        _clock.Text=TimeLabel(elapsed)+"    /    −"+TimeLabel(_audio.Stream.GetLength()-elapsed);
    }

    public override void _Process(double delta)
    {
        if(_frame.ControllerPromptRow!=(_usesMobileLayout && Wa2ControllerSettings.ControllerFooter) ||
            _frame.LeftHandedFooter!=(_usesMobileLayout && Wa2MobileMenuFrame.LeftHandedControls))UpdateCaptionSpace();
        bool snow=IsActivePage() && _game.UiMgr.MobileMotionEnabled;
        if(_snow.Visible!=snow)_snow.Visible=snow;
        if(_snow.Emitting!=snow)_snow.Emitting=snow;
        if(_audio.Stream==null || !_audio.Playing || _audio.StreamPaused)return;
        _tick+=delta;
        if(_tick<.25)return;
        _tick=0;
        UpdateTime();
        int second=(int)_audio.GetPlaybackPosition();
        if(Math.Abs(second-_lastSavedSecond)>=15)SavePosition(second);
    }

    public override void _Notification(int what)
    {
        if(what!=NotificationApplicationPaused && what!=NotificationApplicationFocusOut)return;
        CancelSeekGesture();
        if(_current<0 || !IsInstanceValid(_audio) || _audio.Stream==null)return;
        if(!_audio.StreamPaused)_pausedPosition=_audio.GetPlaybackPosition();
        SavePosition();
        _audio.StreamPaused=true;
        RefreshTransport();
    }

    private static void ValidatePosition(byte[] data)
    {
        if(data.Length!=41 || data[0]!=1 || BitConverter.ToInt32(data,1) is <0 or >25 || BitConverter.ToInt32(data,5)<0)
            throw new InvalidDataException("Invalid radio playback position.");
    }

    private void SavePosition(int? at=null)
    {
        if(_current<0 || _audio.Stream==null || _audioHash==null)return;
        int second=at??(int)PlaybackPosition;
        if(second==_lastSavedSecond)return;
        byte[] data=new byte[41];
        data[0]=1;
        BitConverter.TryWriteBytes(data.AsSpan(1),_chapters[_current].Chapter);
        BitConverter.TryWriteBytes(data.AsSpan(5),second);
        _audioHash.CopyTo(data,9);
        try { ReaderSaveStore.Write(PositionPath,data,ValidatePosition); _lastSavedSecond=second; }
        catch(Exception ex) when(ex is IOException or UnauthorizedAccessException)
        { GD.PushWarning("Could not store radio playback position: "+ex.Message); }
    }

    private void RestorePosition()
    {
        try
        {
            string path=ReaderSaveStore.Resolve(PositionPath,ValidatePosition);
            if(path==null)return;
            var data=ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(path));
            int index=_chapters.FindIndex(c=>c.Chapter==BitConverter.ToInt32(data,1));
            if(index>=0)PlayChapterAt(index,data);
        }
        catch(Exception ex) when(ex is IOException or UnauthorizedAccessException or InvalidDataException)
        { GD.PushWarning("Could not restore radio playback position: "+ex.Message); }
    }

    private void StopPlayback()
    {
        CancelSeekGesture();
        _pausedPosition=null;
        _audio.StreamPaused = false; _audio.StopStream(0);
        if(IsInstanceValid(_game) && IsInstanceValid(_game.SubtitleMgr))_game.SubtitleMgr.StopListening(_audio);
    }
}
