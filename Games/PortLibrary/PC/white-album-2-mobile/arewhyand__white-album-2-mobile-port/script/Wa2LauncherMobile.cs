// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

public partial class Wa2Launcher
{
    private Control _phoneSetup;
    private Wa2SetupPage _setupPage;
    private string _setupPageTitle;
    private ScrollContainer _phoneScroll;
    private VBoxContainer _phoneActions;
    private BoxContainer _phoneBody;
    private VBoxContainer _phoneColumn,_phoneInfo;
    private GridContainer _setupServices;
    private HBoxContainer _setupControllerFooter;
    private Wa2ControllerBadge _setupConfirmGlyph;
    private Label _setupConfirmCaption;
    private readonly Dictionary<Button,string> _setupCaptions=new();
    private Label _folderCaption,_readiness,_instructions,_fileDiagnostics,_phoneName,_phoneBuild;
    private TextureRect _streetPreview,_logoPreview;
    private Button _phonePlay,_phoneCheck,_chooseMain,_chooseSpecial,_androidImport;
    private bool _androidImportBusy,_gameInstallBusy;
    private Button _importZip,_installFromPC,_copyInstallAddress,_cancelInstall;
    private Label _gameInstallStatusLabel;
    private string _gameInstallStatus="",_gameInstallAddress="";
    private bool _gameInstallCanCancel;
    internal string PhoneInstallRoot=>Wa2UiInspection.Enabled?Path.Combine(Wa2UiInspection.Root,"documents"):ProjectSettings.GlobalizePath("user://");
    private Action<string> _setupCommand;
    private Vector2 _phoneSize;
    private Rect2 _phoneSafe;
    private bool _setupControllerVisible;
    private string _setupConfirmSymbol;
    private int _setupLayoutRevision;
    private string _phoneLaunchError="",_phoneStorageWarning="",_previewFolder;
    internal Control SetupControllerScope=>_setupPage?.IsVisibleInTree()==true?_setupPage:this;
    public bool SharedPhoneSetupVisible=>_phoneSetup?.IsVisibleInTree()==true || _setupPage?.IsVisibleInTree()==true;

    internal bool PresentSetupPage(string title,Godot.Collections.Array rows,string body,Action<string> activate)
    {
        if(!SharedPhoneSetupVisible)return false;
        bool refresh=_setupPage!=null && _setupPageTitle==title;
        if(_setupPage==null)
        {
            _setupPage=new Wa2SetupPage();
            AddChild(_setupPage);
            _phoneSetup.Hide();
        }
        _setupPageTitle=title;
        _setupPage.ShowPage(title,rows,body,PhoneLanguage=="ja",activate,()=>CloseSetupPage(),refresh);
        _setupPage.Arrange(_phoneSafe);
        return true;
    }

    internal bool CloseSetupPage()
    {
        if(_setupPage==null)return false;
        _setupPage.Hide();
        _setupPage.QueueFree();
        _setupPage=null;
        _setupPageTitle=null;
        _phoneSetup.Show();
        return true;
    }

    public void ConfigurePhoneSetup(Vector2 viewport,Rect2 safe,bool shared,Action<string> command,string buildLabel="")
    {
        if(!shared)
        {
            if(Visible)_setupLayoutRevision++;
            CloseSetupPage();
            Hide();
            return;
        }
        _setupCommand=command;
        if(_phoneSetup==null)BuildPhoneSetup();
        if(_phoneBuild.Text!=buildLabel)_phoneBuild.Text=buildLabel;
        _phoneBuild.Visible=buildLabel.Length>0;
        Show();
        var showController=Wa2ControllerSettings.ControllerFooter;
        if(showController)
        {
            var family=Wa2ControllerSettings.Family;
            var confirm=Wa2ControllerSettings.Button(Wa2ControllerAction.Confirm);
            var symbol=Wa2ControllerSettings.Glyph(family,confirm);
            if(_setupConfirmSymbol!=symbol)
            {
                _setupConfirmSymbol=symbol;
                _setupConfirmGlyph.Symbol=symbol;
                _setupConfirmGlyph.QueueRedraw();
            }
        }
        if(_phoneSize==viewport && _phoneSafe==safe && _setupControllerVisible==showController)return;
        if(_phoneSize!=viewport || _phoneSafe!=safe)_setupLayoutRevision++;
        _phoneSize=viewport;_phoneSafe=safe;
        _setupControllerVisible=showController;
        Size=viewport;
        _phoneSetup.Size=viewport;
        _setupPage?.Arrange(safe);
        bool portrait=viewport.Y>viewport.X;
        float width=Math.Min(portrait?500:740,safe.Size.X-32);
        float left=safe.GetCenter().X-width/2;
        _phoneScroll.Position=new Vector2(left,safe.Position.Y+12);
        _phoneScroll.Size=new Vector2(width,safe.Size.Y-24-(showController?30:0));
        _setupControllerFooter.Visible=showController;
        _setupControllerFooter.Position=new Vector2(safe.Position.X+16,safe.End.Y-28);
        _setupControllerFooter.Size=new Vector2(width,24);
        _phoneBody.Vertical=portrait || width<560;
        float actionWidth=_phoneBody.Vertical?width:(width-16)/2;
        _setupServices.Columns=actionWidth>=332?2:1;
        _logoPreview.CustomMinimumSize=new Vector2(0,portrait?108:74);
        var diagnosticsParent=portrait?_phoneColumn:_phoneInfo;
        if(_fileDiagnostics.GetParent()!=diagnosticsParent)
            _fileDiagnostics.Reparent(diagnosticsParent,false);
    }

    private void BuildPhoneSetup()
    {
        // The original desktop form still owns the selected folder and language.
        // Phones use the same values through controls that don't require a path keyboard.
        // Native metrics size this form explicitly, including on orientation changes.
        SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        foreach(var child in GetChildren().OfType<CanvasItem>())child.Hide();
        _phoneSetup=new Control {Name="PhoneSetup"};AddChild(_phoneSetup);
        var baseColor=new ColorRect {Color=new Color(.04f,.08f,.11f),MouseFilter=MouseFilterEnum.Ignore};
        _phoneSetup.AddChild(baseColor);baseColor.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        _streetPreview=Wa2SpecialMenu.Artwork(_phoneSetup,null,TextureRect.StretchModeEnum.KeepAspectCovered);
        _streetPreview.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        var shade=new ColorRect {Color=new Color(.02f,.045f,.065f,.77f),MouseFilter=MouseFilterEnum.Ignore};
        _phoneSetup.AddChild(shade);shade.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        _phoneScroll=new ScrollContainer {Name="SetupScroll",HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled};
        _phoneSetup.AddChild(_phoneScroll);
        var track=_phoneScroll.GetVScrollBar();
        var fade=new Wa2MobileBacklogTrack {Name="SetupScrollFade",Bar=track,Indicator=track,MouseFilter=MouseFilterEnum.Ignore};
        _phoneSetup.AddChild(fade);
        _phoneSetup.AddChild(new Wa2MobileTouchList {Scroll=_phoneScroll,
            Buttons=()=>_setupCaptions.Keys.ToArray(),Active=()=>_phoneScroll.IsVisibleInTree(),
            ScrollGestureChanged=fade.SetScrollInteraction,ScrollAttempt=fade.FlashScrollIndicator});
        track.GuiInput+=input=>{if(input is InputEventMouseButton {Pressed:true} || input is InputEventScreenDrag)fade.FlashScrollIndicator();};
        track.AddThemeStyleboxOverride("scroll",new StyleBoxFlat
        {
            BgColor=new Color(.045f,.13f,.17f,.9f),ContentMarginLeft=6,ContentMarginRight=6
        });
        foreach(string state in new[]{"grabber","grabber_highlight","grabber_pressed"})
            track.AddThemeStyleboxOverride(state,new StyleBoxFlat
            {
                BgColor=state=="grabber"?new Color(.34f,.64f,.69f):new Color(.53f,.85f,.89f)
            });
        _phoneColumn=new VBoxContainer {SizeFlagsHorizontal=SizeFlags.ExpandFill};_phoneScroll.AddChild(_phoneColumn);
        Wa2MenuColumn.BalanceNativeScrollbar(_phoneScroll,_phoneColumn);
        _phoneColumn.AddThemeConstantOverride("separation",12);
        _logoPreview=Wa2SpecialMenu.Artwork(_phoneColumn,null);
        _logoPreview.CustomMinimumSize=new Vector2(0,100);
        _phoneName=SetupLabel(_phoneColumn,"WHITE ALBUM2",29,true);
        _phoneName.HorizontalAlignment=HorizontalAlignment.Center;
        _phoneBuild=SetupLabel(_phoneColumn,"",14,false);
        _phoneBuild.Name="SetupBuild";
        _phoneBuild.HorizontalAlignment=HorizontalAlignment.Center;
        var divider=new HSeparator {MouseFilter=MouseFilterEnum.Ignore};
        divider.AddThemeStyleboxOverride("separator",new StyleBoxLine {Color=new Color(.30f,.52f,.57f,.72f),Thickness=1});
        _phoneColumn.AddChild(divider);
        var editions=new HBoxContainer();editions.AddThemeConstantOverride("separation",8);_phoneColumn.AddChild(editions);
        _chooseMain=SetupButton(editions,"Main game","MainEdition",()=>SelectPhoneEdition("Wa2Res"));
        _chooseSpecial=SetupButton(editions,"Special Contents","SpecialEdition",()=>SelectPhoneEdition("Wa2SC"));
        _chooseMain.ToggleMode=_chooseSpecial.ToggleMode=true;
        _phoneBody=new BoxContainer {Vertical=true};
        _phoneBody.AddThemeConstantOverride("separation",16);_phoneColumn.AddChild(_phoneBody);
        _phoneInfo=new VBoxContainer {SizeFlagsHorizontal=SizeFlags.ExpandFill};_phoneBody.AddChild(_phoneInfo);
        _phoneInfo.AddThemeConstantOverride("separation",8);
        _readiness=SetupLabel(_phoneInfo,"",19,true);
        _readiness.Name="SetupReadiness";
        _folderCaption=SetupLabel(_phoneInfo,"",15,false);
        _folderCaption.Name="SetupFolder";
        _instructions=SetupLabel(_phoneInfo,"",15,false);
        _instructions.Name="SetupInstructions";
        _phoneActions=new VBoxContainer {SizeFlagsHorizontal=SizeFlags.ExpandFill};
        _phoneActions.AddThemeConstantOverride("separation",8);
        _phoneBody.AddChild(_phoneActions);
        _phonePlay=SetupButton(_phoneActions,"Play","SetupPlay",Play,true);
        _setupServices=new GridContainer {Columns=2,SizeFlagsHorizontal=SizeFlags.ExpandFill};
        _setupServices.AddThemeConstantOverride("h_separation",8);_setupServices.AddThemeConstantOverride("v_separation",8);
        _phoneActions.AddChild(_setupServices);
        _phoneCheck=SetupButton(_setupServices,"Check files","SetupCheck",()=>RecheckPhoneSetup(recheckArt:true));
        SetupButton(_setupServices,"Game language","SetupLanguage",()=>_setupCommand?.Invoke("languages"));
        SetupButton(_setupServices,"Translations","SetupTranslations",()=>_setupCommand?.Invoke("translations"));
        SetupButton(_setupServices,"About & licenses","SetupLicenses",()=>_setupCommand?.Invoke("licenses"));
        if(Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled)
        {
            _importZip=SetupButton(_phoneActions,"Import Game ZIP","SetupImportZip",()=>_setupCommand?.Invoke("game_install_zip"));
            _installFromPC=SetupButton(_phoneActions,"Install from PC","SetupInstallFromPC",()=>_setupCommand?.Invoke("game_install_wifi"));
            _gameInstallStatusLabel=SetupLabel(_phoneActions,"",15,false);
            _gameInstallStatusLabel.Name="SetupInstallStatus";
            _copyInstallAddress=SetupButton(_phoneActions,"Copy transfer address","SetupCopyInstallAddress",()=>_setupCommand?.Invoke("game_install_copy_address"));
            _cancelInstall=SetupButton(_phoneActions,"Cancel transfer","SetupCancelInstall",()=>_setupCommand?.Invoke("game_install_cancel"));
        }
        if(OS.GetName()=="Android")_androidImport=SetupButton(_phoneActions,"Import game folder","SetupImport",()=>_setupCommand?.Invoke("android_import_game"));
        _fileDiagnostics=SetupLabel(_phoneColumn,"",14,false);
        _fileDiagnostics.Name="SetupFileDetails";
        _setupControllerFooter=new HBoxContainer {Name="SetupControllerFooter",Visible=false,
            Alignment=BoxContainer.AlignmentMode.Begin,MouseFilter=MouseFilterEnum.Ignore};
        _setupControllerFooter.AddThemeConstantOverride("separation",6);
        _phoneSetup.AddChild(_setupControllerFooter);
        var confirmLabel=_setupConfirmCaption=SetupLabel(_setupControllerFooter,"CONFIRM",13,true);
        confirmLabel.AutowrapMode=TextServer.AutowrapMode.Off;
        confirmLabel.VerticalAlignment=VerticalAlignment.Center;
        confirmLabel.AddThemeColorOverride("font_color",new Color(.66f,.88f,.91f));
        _setupConfirmGlyph=new Wa2ControllerBadge {CustomMinimumSize=new Vector2(22,22),
            SizeFlagsVertical=SizeFlags.ShrinkCenter,MouseFilter=MouseFilterEnum.Ignore};
        _setupControllerFooter.AddChild(_setupConfirmGlyph);
        RefreshPhoneSetup();
    }

    private static Label SetupLabel(Container parent,string text,int size,bool heading)
    {
        var label=new Label {Text=text,AutowrapMode=TextServer.AutowrapMode.WordSmart,
            MouseFilter=MouseFilterEnum.Ignore};
        label.AddThemeFontOverride("font",heading?Wa2MenuTypography.Heading:Wa2MenuTypography.Body);
        label.AddThemeFontSizeOverride("font_size",size);
        label.AddThemeColorOverride("font_color",new Color(.86f,.94f,.96f));
        parent.AddChild(label);return label;
    }

    private Button SetupButton(Container parent,string title,string name,Action invoke,bool primary=false)
    {
        var button=new Button {Text=title,Name=name,CustomMinimumSize=new Vector2(96,primary?52:48),
            AutowrapMode=TextServer.AutowrapMode.WordSmart,TextOverrunBehavior=TextServer.OverrunBehavior.NoTrimming,
            SizeFlagsHorizontal=SizeFlags.ExpandFill,ActionMode=BaseButton.ActionModeEnum.Release,AccessibilityName=title};
        _setupCaptions.Add(button,title);
        button.AddThemeFontOverride("font",Wa2MenuTypography.Heading);
        button.AddThemeFontSizeOverride("font_size",primary?22:16);
        StyleBoxFlat Plate(Color color)=>new(){BgColor=color,BorderColor=new Color(.36f,.69f,.74f,.9f),
            BorderWidthTop=1,BorderWidthBottom=1,BorderWidthLeft=1,BorderWidthRight=1,
            ContentMarginLeft=8,ContentMarginRight=8,ContentMarginTop=3,ContentMarginBottom=3,
            CornerRadiusTopLeft=4,CornerRadiusTopRight=4,CornerRadiusBottomLeft=4,CornerRadiusBottomRight=4};
        var idle=Plate(primary?new Color(.26f,.68f,.73f):new Color(.06f,.15f,.19f,.96f));
        var hover=Plate(primary?new Color(.36f,.78f,.82f):new Color(.08f,.28f,.33f));
        var pressed=Plate(primary?new Color(.18f,.57f,.62f):new Color(.13f,.39f,.42f));
        button.AddThemeStyleboxOverride("pressed",pressed);
        button.AddThemeStyleboxOverride("disabled",Plate(new Color(.09f,.15f,.19f,.94f)));
        if(primary)
        {
            foreach(string state in new[]{"font_color","font_hover_color","font_focus_color","font_pressed_color"})
                button.AddThemeColorOverride(state,new Color(.025f,.11f,.15f));
            button.AddThemeColorOverride("font_disabled_color",new Color(.47f,.60f,.65f));
        }
        var focus=new StyleBoxFlat {DrawCenter=false,BorderColor=new Color(.56f,.84f,.88f)};
        focus.SetCornerRadiusAll(4);
        focus.SetBorderWidthAll(1);
        button.AddThemeStyleboxOverride("focus",focus);
        if(!primary)button.AddThemeColorOverride("font_pressed_color",new Color(1,.93f,.56f));
        int pressedRevision=-1;
        bool previousSelection=false;
        button.ButtonDown+=()=>
        {
            pressedRevision=_setupLayoutRevision;
            previousSelection=button.ButtonPressed;
        };
        button.Pressed+=()=>
        {
            if(pressedRevision==_setupLayoutRevision)invoke();
            else if(button.ToggleMode)button.SetPressedNoSignal(previousSelection);
        };
        BindSetupHover(button,idle,hover,pressed);
        parent.AddChild(button);
        return button;
    }

    private void BindSetupHover(Button button,StyleBox idle,StyleBox hover,StyleBox pressed)
    {
        bool mouse=false,held=false;
        int revision=0;
        void UpdatePlate()
        {
            bool active=mouse || held || button.HasFocus() && Wa2ControllerSettings.ControllerPresent;
            button.AddThemeStyleboxOverride("hover",active?hover:idle);
            button.AddThemeStyleboxOverride("normal",active?hover:idle);
            button.AddThemeStyleboxOverride("pressed",held?hover:pressed);
        }
        void Clear()
        {
            revision++;
            mouse=held=false;
            UpdatePlate();
        }
        button.GuiInput+=async input=>{
            if(input is InputEventMouseMotion { Device:not -1,ButtonMask:0 } && !mouse && !button.Disabled)
            {
                mouse=true;
                UpdatePlate();
            }
            if(input is not InputEventMouseButton { Device:-1,ButtonIndex:MouseButton.Left,Pressed:true } || button.Disabled)return;
            Clear();
            int press=revision,layout=_setupLayoutRevision;
            await ToSignal(GetTree().CreateTimer(Wa2Haptics.HoldDelaySeconds,ignoreTimeScale:true),SceneTreeTimer.SignalName.Timeout);
            if(!IsInstanceValid(button) || press!=revision || layout!=_setupLayoutRevision ||
               button.Disabled || !button.IsVisibleInTree() || !button.IsPressed())return;
            held=true;
            UpdatePlate();
        };
        button.MouseExited+=Clear;
        button.ButtonUp+=()=>{if(!mouse)Clear();};
        button.VisibilityChanged+=Clear;
        button.FocusEntered+=UpdatePlate;
        button.FocusExited+=UpdatePlate;
        _phoneScroll.ScrollStarted+=Clear;
        UpdatePlate();
    }

    private void SelectPhoneEdition(string folder)
    {
        string documents=PhoneInstallRoot;
        _directory.Text=Path.Combine(documents,folder);
        _phoneLaunchError="";
        RefreshPhoneSetup();
        _phoneScroll.ScrollVertical=0;
    }

    public void SetSetupLanguage(string language)
    {
        int index=Array.IndexOf(_languages,language);
        if(index<0)return;
        _hasLanguageChoice=true;
        _language.Selected=index;_phoneLaunchError="";
        RefreshPhoneSetup();
    }

    public void RecheckPhoneSetup(bool recheckArt=false)
    {
        _phoneLaunchError="";
        RefreshPhoneSetup(recheckArt);
        if(_phoneScroll!=null)_phoneScroll.ScrollVertical=0;
    }

    internal void SetAndroidImportBusy(bool busy)
    {
        _androidImportBusy=busy;
        RefreshPhoneSetup();
    }

    internal void UsePhoneInstallEdition(string edition)=>SelectPhoneEdition(edition);

    internal void SetGameInstallStatus(string message,string address,bool busy,bool canCancel)
    {
        bool changed=_gameInstallBusy!=busy;
        if(!changed && _gameInstallStatus==message && _gameInstallAddress==address && _gameInstallCanCancel==canCancel)return;
        _gameInstallStatus=message;_gameInstallAddress=address;_gameInstallBusy=busy;_gameInstallCanCancel=canCancel;
        if(changed)RefreshPhoneSetup();
        else UpdateInstallControls();
    }

    internal string NativeInstallStatus(string fallback)=>_gameInstallStatus.Length==0?fallback:
        string.Join("\n",new[]{_gameInstallStatus,_gameInstallAddress}.Where(value=>value.Length>0));

    private void UpdateInstallControls()
    {
        if(_importZip==null)return;
        _importZip.Disabled=_installFromPC.Disabled=_gameInstallBusy || _androidImportBusy;
        string text=string.Join("\n",new[]{_gameInstallStatus,_gameInstallAddress}.Where(value=>value.Length>0));
        _gameInstallStatusLabel.Text=text;
        _gameInstallStatusLabel.Visible=text.Length>0;
        _gameInstallStatusLabel.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Body,text,PhoneLanguage=="ja"));
        _copyInstallAddress.Visible=_gameInstallAddress.Length>0;
        _cancelInstall.Visible=_gameInstallCanCancel;
    }

    private void RefreshPhoneSetup(bool recheckArt=false)
    {
        if(_phoneSetup==null)return;
        // Game files may arrive from Files after the first launch.
        if(!_hasLanguageChoice)_language.Selected=Array.IndexOf(_languages,InstalledLanguage);
        bool japanese=PhoneLanguage=="ja";
        string Local(string english,string translation)=>japanese?translation:english;
        foreach(var (button,title) in _setupCaptions)
        {
            button.Text=button.AccessibilityName=Wa2MenuText.Display(title,japanese);
            button.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Heading,button.Text,japanese));
        }
        _setupConfirmCaption.Text=Wa2MenuText.Display("CONFIRM",japanese);
        _setupConfirmCaption.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Heading,_setupConfirmCaption.Text,japanese));
        string folder=PhoneResourceDirectory;
        string name=Path.GetFileName(Path.TrimEndingDirectorySeparator(folder));
        string language=PhoneLanguage switch {"en"=>"English","zh-Hans"=>"Simplified Chinese","zh-Hant"=>"Traditional Chinese",_=>"Japanese"};
        string identity=$"{name}  ·  {Wa2MenuText.Display(language,japanese)}";
        string detail;
        string missingDetails="";
        bool ready=false;
        bool main=name.Equals("Wa2Res",StringComparison.OrdinalIgnoreCase);
        try
        {
            if(!Directory.Exists(folder))detail=_importZip!=null
                ? Local("Choose Import Game ZIP for files downloaded to this device, or Install from PC to send an installation over Wi-Fi.",
                    "端末にダウンロードした場合は「ゲーム ZIP を取り込む」、パソコンから Wi-Fi で転送する場合は「PC からインストール」を選んでください。")
                : OS.GetName()=="Android"
                ? Local($"Select Import game folder and choose your prepared {name} folder.", $"「ゲームフォルダーを取り込む」を選び、用意した {name} フォルダーを指定してください。")
                : Local($"In Files, copy your prepared {name} folder into WHITE ALBUM2 on this device. Then select Check files.",
                    $"「ファイル」アプリで用意した {name} フォルダーを端末内の「WHITE ALBUM2」にコピーし、「ファイルを確認」を選んでください。");
            else if(main && new Wa2GameData(folder,"ja").IsSpecialContents)
                detail=Local("The Introductory Chapter folder (IC) is missing. Copy the full installation, with IC inside Wa2Res.",
                    "序章のフォルダー（IC）が見つかりません。IC を含むすべてのファイルを Wa2Res にコピーしてください。");
            else
            {
                var data=new Wa2GameData(folder,PhoneLanguage);
                main=!data.IsSpecialContents;
                if(data.TranslationLabel.Length>0)identity+="\n"+data.TranslationLabel;
                var missing=data.MissingArchives();
                if (missing.Length == 0)
                {
                    if (recheckArt) data.CheckResources();
                    ready = true;
                    detail = recheckArt ? Local("Archive indexes, chapter entries, and font entries checked.","アーカイブ、章データ、フォントの項目を確認しました。") :
                        Local("Select Check files to validate this installation.","「ファイルを確認」を選ぶと、インストール内容を確認できます。");
                }
                else
                {
                    detail = Local($"{missing.Length} {(missing.Length == 1 ? "file is" : "files are")} missing. Follow the paths below, then select Check files.",
                        $"{missing.Length} 件のファイルが見つかりません。下の一覧に従ってファイルをそろえ、「ファイルを確認」を選んでください。");
                    missingDetails = Wa2MenuText.Display("Missing files",japanese)+"\n"+string.Join("\n", missing);
                }
            }
        }
        catch(Exception ex) when(ex is IOException or InvalidDataException or ArgumentException or UnauthorizedAccessException)
        {
            detail=ex.Message;
            if(PhoneLanguage=="en" && Directory.Exists(folder))detail+="\nUse Game language for the original Japanese installation.";
        }
        _folderCaption.Text=identity;
        _readiness.Text=Wa2MenuText.Display(_phoneLaunchError.Length>0?"Launch could not finish":ready?"Required files found":"Game files needed",japanese);
        _readiness.Modulate=ready && _phoneLaunchError.Length==0?new Color(.71f,1,.94f):new Color(1,.85f,.54f);
        _instructions.Text=_phoneLaunchError.Length>0 && ready?_phoneLaunchError:
            string.Join("\n\n",new[]{_phoneLaunchError,detail}.Where(s=>s.Length>0));
        bool android=OS.GetName()=="Android";
        if(!ready && _phoneLaunchError.Length==0)
        {
            string size=main?"8–9 GB":"4–5 GB";
            _instructions.Text+="\n\n"+(android
                ? Local($"Allow about {size} of free internal space for the app’s copy, in addition to the source folder.",
                    $"元のフォルダーとは別に、コピー用として内部ストレージに約 {size} の空き容量が必要です。")
                : Local($"Allow about {size} of free storage for this edition. The exact size depends on your files.",
                    $"空き容量は約 {size} が目安です。必要な容量はファイルによって異なります。"));
        }
        if(ready && _phoneLaunchError.Length==0)
        {
            _instructions.Text+="\n\n"+(android
                ? Local("After import succeeds, you can delete the source copy you selected in Android Files.",
                    "取り込みが完了したら、Android のファイル選択画面で指定した元のコピーを削除できます。")
                : Local("Once Check files succeeds, you can delete the transfer ZIP or extra copy. Keep the game folder inside WHITE ALBUM2.",
                    "ファイルの確認が終わったら、転送に使った ZIP や予備のコピーは削除できます。「WHITE ALBUM2」内のゲームフォルダーは残してください。"));
        }
        string storageWarning=Wa2MenuText.Message(_phoneStorageWarning,japanese);
        _fileDiagnostics.Text=string.Join("\n\n",new[]{missingDetails,storageWarning}.Where(s=>s.Length>0));
        _fileDiagnostics.Visible=_fileDiagnostics.Text.Length>0;
        _phonePlay.Disabled=!ready || _androidImportBusy || _gameInstallBusy ||
            (Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled) && Wa2FactoryReset.Pending(FactoryResetRoot);
        _chooseMain.Disabled=_chooseSpecial.Disabled=_phoneCheck.Disabled=_androidImportBusy || _gameInstallBusy;
        if (_androidImport != null)
        {
            _androidImport.Disabled=_androidImportBusy || _gameInstallBusy;
            if (_androidImportBusy) _instructions.Text=Local("Choose a folder in Android Files. Leave the app open while the archives are copied and checked.",
                "Android のファイル選択画面でフォルダーを選んでください。コピーと確認が終わるまで、このアプリを開いたままにしてください。");
        }
        UpdateInstallControls();
        _readiness.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Heading,_readiness.Text,japanese));
        foreach(var label in new[]{_folderCaption,_instructions,_fileDiagnostics})
            label.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Body,label.Text,japanese));
        _chooseMain.SetPressedNoSignal(main);
        _chooseSpecial.SetPressedNoSignal(!main);
        if(recheckArt || folder!=_previewFolder)LoadPhoneArtwork(folder);
        _phoneCheck.AddThemeColorOverride("font_color",ready?new Color(.86f,.94f,.96f):new Color(.72f,1,.95f));
    }

    private void LoadPhoneArtwork(string folder)
    {
        _previewFolder=folder;
        _streetPreview.Texture=_logoPreview.Texture=null;
        try
        {
            string archive=Path.Combine(folder,"grp.pak");
            if(System.IO.File.Exists(archive))
            {
                var entries=new Dictionary<string,FileEntry>();
                Wa2Resource.LoadPak(archive,entries);
                _logoPreview.Texture=Preview(archive,entries.GetValueOrDefault("t0011.tga"));
                _streetPreview.Texture=Preview(archive,entries.GetValueOrDefault("t0000.tga"));
            }
        }
        catch(Exception ex) when(ex is IOException or InvalidDataException or UnauthorizedAccessException or ArgumentException or IndexOutOfRangeException)
        {
            GD.PushWarning("Setup artwork could not be read: "+ex.Message);
        }
        _phoneName.Visible=_logoPreview.Texture==null;
        _logoPreview.Visible=!_phoneName.Visible;
    }

    private static Texture2D Preview(string archive,FileEntry entry)
    {
        const int limit=16*1024*1024;
        if(entry==null || entry.Size<18 || entry.Size>limit)return null;
        var data=Wa2Resource.ReadArchiveMember(archive,entry,limit);
        if(data.Length<18)return null;
        int width=data[12]|data[13]<<8,height=data[14]|data[15]<<8;
        if(width==0 || height==0 || (long)width*height>4_000_000)return null;
        using var image=Wa2Resource.DecodeTga(data);
        return ImageTexture.CreateFromImage(image);
    }
}
