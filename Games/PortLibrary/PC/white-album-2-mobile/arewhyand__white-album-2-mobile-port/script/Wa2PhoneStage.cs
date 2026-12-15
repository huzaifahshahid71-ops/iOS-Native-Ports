// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using System.Collections.Generic;

// Presentation-only mirror: never change the VM's 1280x720 render target,
// sprite offsets, materials, save thumbnails or animation state.
public partial class Wa2PhoneStage : Node
{
    private Wa2EngineMain _game;
    private Vector2 _size;
    private float _top;
    private bool _original;
    private bool _experimental, _softBackdrop;
    private Texture2D _winterTexture;
    private CanvasLayer _layer;
    private Control _logoSurround;
    private Texture2D _logoFrame;
    private Control _scene, _cast;
    private Node2D _bitmapLayer;
    private TextureRect _ambient, _blurInput, _horizontalInput;
    private SubViewport _horizontalViewport;
    private SubViewport _blurViewport;
    private SubViewport _backdropSource;
    private ColorRect _backdropBackground, _backdropMask;
    private ColorRect _background, _mask;
    private AnimatedSprite2D _rain;
    private readonly Dictionary<GpuParticles2D, GpuParticles2D> _weather = new();
    private static readonly StringName[] PortraitParameters = { "cur_texture", "next_texture", "mask_texture",
        "cur_scale", "next_scale", "cur_offset", "next_offset", "blend", "fead_weight", "canvas_size", "center" };
    private readonly Dictionary<Wa2Image, ColorRect> _portraits = new();
    private readonly Dictionary<Wa2Sprite, Sprite2D> _bitmapMirrors = new();
    private readonly Dictionary<ShaderMaterial, Dictionary<StringName, Variant>> _uniforms = new();
    private int _backdropFrames;
    private bool _keepAuthoredFrame;
    private bool _charactersHidden;
    private int _backgroundDim=-1;
    private Color _backdropTint;
    private readonly List<Rect2> _visibleBounds = new();
    public bool Recomposed { get; private set; }
    internal bool MovableCast { get; private set; }
    internal Rect2 CastPlacementBand { get; private set; }
    internal static bool HasIllustration(Wa2EngineMain game) =>
        HasIllustration(game.BgTexture) || HasIllustration(game.MaskTexture);
    private static bool HasIllustration(Wa2Image layer) => layer.Visible &&
        (IsIllustration(layer.GetCurTexture()) || IsIllustration(layer.GetNextTexture()));
    public float ReaderTop { get; private set; }

    public override void _Ready()
    {
        ProcessPriority = 1001;
        _layer = new CanvasLayer { Layer = -1 };
        AddChild(_layer);
        _logoSurround = new Control { Visible = false, MouseFilter = Control.MouseFilterEnum.Ignore };
        _logoSurround.Draw += DrawLogoSurround;
        _logoSurround.Resized += _logoSurround.QueueRedraw;
        _layer.AddChild(_logoSurround);
        // Render only authored background planes. A viewport screenshot also
        // contains characters and dialogue, which must never be repeated here.
        _backdropSource = new SubViewport { Size = new Vector2I(256, 144), Disable3D = true,
            RenderTargetUpdateMode = SubViewport.UpdateMode.Disabled };
        AddChild(_backdropSource);
        _backdropBackground = MakePlane(); _backdropMask = MakePlane();
        foreach (var plane in new[] { _backdropBackground, _backdropMask })
        {
            plane.Material = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/mask.gdshader") };
            _backdropSource.AddChild(plane);
        }
        // Continuous Gaussian passes avoid the old displaced scene copies.
        // All passes remain small and use background planes only.
        _horizontalViewport = new SubViewport { Size = new Vector2I(256, 144), Disable3D = true,
            RenderTargetUpdateMode = SubViewport.UpdateMode.Disabled };
        AddChild(_horizontalViewport);
        var horizontal = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/phone_blur.gdshader") };
        horizontal.SetShaderParameter("direction", new Vector2(1, 0));
        _horizontalInput = new TextureRect { Size = new Vector2(256, 144), Texture = _backdropSource.GetTexture(),
            ExpandMode = TextureRect.ExpandModeEnum.IgnoreSize, TextureFilter = CanvasItem.TextureFilterEnum.Linear,
            Material = horizontal };
        _horizontalViewport.AddChild(_horizontalInput);
        _blurViewport = new SubViewport { Size = new Vector2I(256, 144), Disable3D = true,
            RenderTargetUpdateMode = SubViewport.UpdateMode.Disabled };
        AddChild(_blurViewport);
        var vertical = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/phone_blur.gdshader") };
        vertical.SetShaderParameter("direction", new Vector2(0, 1));
        _blurInput = new TextureRect { Size = new Vector2(256, 144), Texture = _horizontalViewport.GetTexture(),
            ExpandMode = TextureRect.ExpandModeEnum.IgnoreSize, TextureFilter = CanvasItem.TextureFilterEnum.Linear,
            Material = vertical };
        _blurViewport.AddChild(_blurInput);
        _ambient = new TextureRect { Texture = _blurViewport.GetTexture(),
            ExpandMode = TextureRect.ExpandModeEnum.IgnoreSize, MouseFilter = Control.MouseFilterEnum.Ignore,
            TextureFilter = CanvasItem.TextureFilterEnum.Linear,
            Material = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/phone_ambient.gdshader") } };
        _layer.AddChild(_ambient);
        _scene = new Control { MouseFilter = Control.MouseFilterEnum.Ignore, ClipContents = true };
        _layer.AddChild(_scene);
        _background = MakePlane(); _scene.AddChild(_background);
        _cast = new Control { MouseFilter = Control.MouseFilterEnum.Ignore, ZIndex = 1 };
        _scene.AddChild(_cast);
        _bitmapLayer=new Node2D();
        _scene.AddChild(_bitmapLayer);
        _mask = MakePlane(); _mask.ZIndex = 90; _scene.AddChild(_mask);
        foreach (var plane in new[] { _background, _mask })
            plane.Material = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/phone_scene.gdshader") };
        _rain = new AnimatedSprite2D { ZIndex = 80 }; _scene.AddChild(_rain);
    }

    private void DrawLogoSurround()
    {
        Vector2 size = _logoSurround.Size;
        if (_logoFrame == null)
        {
            _logoSurround.DrawRect(new Rect2(Vector2.Zero, size), Colors.Black);
            return;
        }

        // The encoded outermost scanlines darken during the fade. Sample just
        // inside the picture so that artifact does not fill the portrait margins.
        Vector2 half = new(size.X, size.Y / 2);
        Vector2 row = new(_logoFrame.GetWidth(), 1);
        int inset = Math.Min(4, (_logoFrame.GetHeight() - 1) / 2);
        _logoSurround.DrawTextureRectRegion(_logoFrame, new Rect2(Vector2.Zero, half), new Rect2(new Vector2(0, inset), row));
        _logoSurround.DrawTextureRectRegion(_logoFrame, new Rect2(0, half.Y, half.X, size.Y - half.Y),
            new Rect2(new Vector2(0, _logoFrame.GetHeight() - 1 - inset), row));
    }

    private static ColorRect MakePlane() => new() { Size = new Vector2(1280, 720),
        MouseFilter = Control.MouseFilterEnum.Ignore };

    private static bool IsIllustration(Texture2D texture) =>
        texture?.ResourceName is string name &&
        (name.StartsWith("v", StringComparison.OrdinalIgnoreCase) || name.StartsWith("h", StringComparison.OrdinalIgnoreCase));

    private static bool CanMirrorBitmap(Node node) =>
        node is Wa2Sprite { Mode: 0 or 1 or 3 or 4, TopLevel: false } && node.GetChildCount() == 0;

    private void MirrorBitmaps(IReadOnlyList<CanvasItem> bitmaps)
    {
        foreach (var (source, mirror) in _bitmapMirrors.ToArray())
        {
            if (!IsInstanceValid(source) || source.IsQueuedForDeletion() || source.GetParent() != _game.BmpContainer)
            {
                mirror.QueueFree();
                _bitmapMirrors.Remove(source);
            }
            else mirror.Hide();
        }

        if (bitmaps.Count == 0) return;
        Vector2 scale = _game.Scale;
        var frame = new Transform2D(0, scale, 0, _game.Position + _game.SubViewport.Position * scale);
        for(int index=0;index<bitmaps.Count;index++)
        {
            var source=(Wa2Sprite)bitmaps[index];
            if (!_bitmapMirrors.TryGetValue(source, out var mirror))
            {
                mirror = new Sprite2D();
                _bitmapLayer.AddChild(mirror);
                _bitmapMirrors.Add(source, mirror);
            }
            // Bitmap props use authored canvas coordinates. Keep their
            // proportion, layer and animation while the stage stays in portrait.
            if(mirror.GetIndex()!=index)_bitmapLayer.MoveChild(mirror,index);
            mirror.Transform = frame * source.Transform;
            mirror.ZIndex = source.ZIndex + (source.ZAsRelative ? _game.BmpContainer.ZIndex : 0);
            mirror.Material = source.Material;
            mirror.Texture = source.Texture;
            mirror.Centered = source.Centered;
            mirror.Offset = source.Offset;
            mirror.FlipH = source.FlipH;
            mirror.FlipV = source.FlipV;
            mirror.Hframes = source.Hframes;
            mirror.Vframes = source.Vframes;
            mirror.Frame = source.Frame;
            mirror.RegionEnabled = source.RegionEnabled;
            mirror.RegionRect = source.RegionRect;
            mirror.TextureFilter = source.TextureFilter;
            mirror.Modulate = _game.BmpContainer.Modulate * source.Modulate;
            mirror.SelfModulate = source.SelfModulate;
            mirror.Show();
        }
    }

    public void Configure(Wa2EngineMain game, Vector2 size, float safeTop, bool original = false,
        bool experimental = false, bool softBackdrop = false, bool winterBackdrop = false)
    {
        if (_game != game) { _keepAuthoredFrame = false; _charactersHidden=false; _backgroundDim=-1; }
        _game = game; _size = size; _top = safeTop; _original = original;
        _experimental = experimental; _softBackdrop = softBackdrop || winterBackdrop;
        _scene.Size = size; _ambient.Size = size;
        var ambient = (ShaderMaterial)_ambient.Material;
        SetParameter(ambient,"display_aspect", size.X / size.Y);
        SetParameter(ambient,"display_size", size);
        SetParameter(ambient,"art_rect", new Vector4(game.Position.X,game.Position.Y,1280*game.Scale.X,720*game.Scale.Y));
        if (winterBackdrop && _winterTexture == null) _winterTexture = Wa2PhoneTheme.Snowflake();
        SetParameter(ambient,"winter", winterBackdrop && _winterTexture != null);
        if (_winterTexture != null) SetParameter(ambient,"winter_texture", _winterTexture);
        // _Process runs immediately after the bridge. Do not mirror the entire
        // scene twice per frame merely because UIKit sent unchanged metrics.
    }

    public override void _Process(double delta) => UpdatePresentation();

    private Rect2 InkBounds(Texture2D texture)
    {
        if (texture == null) return new Rect2();
        Rect2 rect = texture.HasMeta("wa2_ink") ? texture.GetMeta("wa2_ink").AsRect2() :
            new Rect2(Vector2.Zero, texture.GetSize());
        rect.Position += new Vector2((1280 - texture.GetWidth()) / 2f, 720 - texture.GetHeight());
        return rect;
    }

    private float HeadCenter(Texture2D texture) => texture.HasMeta("wa2_head_x") ?
        texture.GetMeta("wa2_head_x").AsSingle() + (1280-texture.GetWidth())/2f : InkBounds(texture).GetCenter().X;

    private Rect2 PortraitInk(Texture2D texture, Vector2 scale, Vector2 offset, float shift)
    {
        var ink=InkBounds(texture);
        var origin=(Vector2.One-scale)*new Vector2(640,360)+new Vector2(shift,0);
        var first=(ink.Position-offset)*scale+origin;
        var last=(ink.End-offset)*scale+origin;
        return new Rect2(first.Min(last),(last-first).Abs());
    }

    private bool SetParameter(ShaderMaterial material, StringName name, Variant value)
    {
        if (!_uniforms.TryGetValue(material, out var values)) _uniforms[material] = values = new();
        if (values.TryGetValue(name, out var previous)) {
            // Object Variants may wrap the same native texture in distinct
            // handles. Compare resource identity, not the wrapper's storage.
            bool equal = previous.VariantType == Variant.Type.Object && value.VariantType == Variant.Type.Object
                ? previous.AsGodotObject()?.GetInstanceId() == value.AsGodotObject()?.GetInstanceId()
                : previous.Equals(value);
            if (equal) return false;
        }
        values[name] = value; material.SetShaderParameter(name, value); return true;
    }

    private bool Mirror(ColorRect target, Wa2Image source, float scale, Vector2 position)
    {
        bool changed = target.Color != source.Color || target.Modulate != source.Modulate ||
            target.SelfModulate != source.SelfModulate || target.Visible != source.Visible ||
            target.Position != position || target.Scale != Vector2.One * scale;
        if (target.Material is ShaderMaterial material)
        {
            foreach (var parameter in PortraitParameters)
                changed |= SetParameter(material, parameter, ((ShaderMaterial)source.Material).GetShaderParameter(parameter));
            changed |= SetParameter(material,"cur_valid", source.GetCurTexture() != null);
            changed |= SetParameter(material,"next_valid", source.GetNextTexture() != null);
            changed |= SetParameter(material,"mask_valid", source.GetMaskTexture() != null);
        }
        target.Color = source.Color;
        target.Modulate = source.Modulate;
        target.SelfModulate = source.SelfModulate;
        target.Visible = source.Visible;
        target.Position = position;
        target.Scale = Vector2.One * scale;
        return changed;
    }

    private void UpdatePresentation()
    {
        if (_game == null || _size.X <= 0 || !IsInstanceValid(_game)) return;
        bool movie = _game.IsMovieActive;
        bool hideCharacters=_game.State==Wa2EngineMain.GameState.GAME &&
            _game.Prefs?.GetConfig("hide_character_portraits")==1;
        if(_charactersHidden!=hideCharacters)
        {
            _charactersHidden=hideCharacters;
            foreach(var actor in _game.Chars)
                if(actor.Material is ShaderMaterial shader)shader.SetShaderParameter("hide_character_layer",hideCharacters);
        }
        int backgroundDim=_game.State==Wa2EngineMain.GameState.GAME && !movie
            ? _game.Prefs?.SceneDimPercent??0 : 0;
        float sceneLight=1f-.45f*backgroundDim/100f;
        if(_backgroundDim!=backgroundDim)
        {
            _backgroundDim=backgroundDim;
            foreach(var plane in new CanvasItem[] { _game.BgTexture,_game.MaskTexture,_background,_mask,_ambient })
                ((ShaderMaterial)plane.Material).SetShaderParameter("background_light",sceneLight);
            foreach(var actor in _game.Chars)
                ((ShaderMaterial)actor.Material).SetShaderParameter("background_light",sceneLight);
            foreach(var portrait in _portraits.Values)
                ((ShaderMaterial)portrait.Material).SetShaderParameter("background_light",sceneLight);
        }
        bool backdropChanged = Mirror(_backdropBackground, _game.BgTexture, 0.2f, Vector2.Zero);
        backdropChanged |= Mirror(_backdropMask, _game.MaskTexture, 0.2f, Vector2.Zero);
        // Global tint is animated outside these image materials. Wake cached
        // passes for it as well, without reading back GPU shader state.
        backdropChanged |= _backdropTint != _game.FBColor;
        _backdropTint = _game.FBColor;
        bool wasAmbientVisible = _ambient.Visible;
        bool cgVisible = false;
        // Keep the same authored transition, substituting only a 4x4 color field
        // for indivisible CGs. No faces or dialogue are repeated in the surround.
        foreach (var pair in new[] { (_backdropBackground, _game.BgTexture), (_backdropMask, _game.MaskTexture) })
        {
            var material = (ShaderMaterial)pair.Item1.Material;
            void ColorField(string prefix, Texture2D texture)
            {
                bool cg = IsIllustration(texture);
                cgVisible |= cg && pair.Item2.Visible;
                bool field = cg && texture.HasMeta("wa2_surround");
                backdropChanged |= SetParameter(material, prefix + "_color_field", field);
                if (field) backdropChanged |= SetParameter(material, prefix + "_color_texture", texture.GetMeta("wa2_surround"));
                else if (cg) backdropChanged |= SetParameter(material, prefix + "_valid", false);
            }
            ColorField("cur", pair.Item2.GetCurTexture());
            ColorField("next", pair.Item2.GetNextTexture());
        }
        _logoSurround.Size = _size;
        _logoSurround.Visible = _size.Y > _size.X && _game.State == Wa2EngineMain.GameState.LOGO;
        var frame = _logoSurround.Visible && _game.VideoPlayer.Visible ? _game.VideoPlayer.FrameTexture : null;
        if (_logoFrame != frame)
        {
            _logoFrame = frame;
            _logoSurround.QueueRedraw();
        }
        _ambient.Visible = !_logoSurround.Visible && _softBackdrop && _game.State is Wa2EngineMain.GameState.GAME or Wa2EngineMain.GameState.LOGO or Wa2EngineMain.GameState.OP;
        // CGs stay intact inside this compositor, including while they fade.
        // Full-scene bitmap masks still require the original VM composition.
        bool portraitRequested = _experimental && !_original && !movie && _size.Y > _size.X &&
            _game.State == Wa2EngineMain.GameState.GAME && !_game.UiMgr.UICalender.Visible && _game.Chars != null;
        var bitmaps = portraitRequested && _game.BmpContainer.Visible
            ? _game.BmpContainer.GetChildren().OfType<CanvasItem>()
                .Where(overlay => overlay.Visible && !overlay.IsQueuedForDeletion()).ToArray()
            : Array.Empty<CanvasItem>();
        bool scriptedOverlay = bitmaps.Any(overlay => !CanMirrorBitmap(overlay));
        bool canRecompose = portraitRequested && !scriptedOverlay;
        var visible = canRecompose && !hideCharacters && (_game.CharGroup as CanvasItem)?.Visible!=false ? _game.Chars.Select((sprite, index) => (sprite, index))
            .Where(p => p.sprite.Visible && (p.sprite.GetCurTexture() != null || p.sprite.GetNextTexture() != null))
            .OrderBy(p => p.sprite.GetIndex()).ToArray() : Array.Empty<(Wa2Image sprite,int index)>();
        var slots = visible.Select(p=>Wa2Def.CharPos[p.index]).OrderBy(x=>x).ToArray();
        // Keep tightly authored stacks together. Three separated characters
        // can use the same stable mobile columns as one or two.
        bool compatibleCast = slots.Length switch {
            <=1 => true,
            2 => slots[1]-slots[0]>=160,
            3 => slots[1]-slots[0]>=256 && slots[2]-slots[1]>=256,
            _ => false
        };
        // An authored overlapping cast or script overlay needs the VM's
        // composition. If it leaves during a wipe into a CG, keep that render
        // path for the incoming and settled CG. Even with equal fitted bounds,
        // switching at commit shifts sampling by a fraction of a pixel.

        bool holdCgFrame = portraitRequested && _keepAuthoredFrame &&
            HasIllustration(_game);
        _keepAuthoredFrame = portraitRequested &&
            (scriptedOverlay || !compatibleCast || holdCgFrame);
        Recomposed = portraitRequested && !_keepAuthoredFrame;
        MovableCast=Recomposed && visible.Length>0 && !cgVisible;
        _scene.Visible = Recomposed;
        // A covered/disabled backdrop does not need its own render pass.
        _ambient.Visible &= !Recomposed || cgVisible;
        // Movies are indivisible compositions; do not repeat their actors in a fill.
        _ambient.Visible &= !movie;
        // Give the three dependent passes time to settle, then retain their
        // texture without rendering them again until an authored plane changes.
        // Fades/masks change uniforms each frame and therefore remain animated.
        if (_ambient.Visible && (backdropChanged || !wasAmbientVisible)) _backdropFrames = 3;
        bool renderBackdrop = _ambient.Visible && _backdropFrames > 0;
        if (_backdropFrames > 0) _backdropFrames--;
        _backdropSource.RenderTargetUpdateMode = renderBackdrop ? SubViewport.UpdateMode.Always : SubViewport.UpdateMode.Disabled;
        _horizontalViewport.RenderTargetUpdateMode = renderBackdrop ? SubViewport.UpdateMode.Always : SubViewport.UpdateMode.Disabled;
        _blurViewport.RenderTargetUpdateMode = renderBackdrop ? SubViewport.UpdateMode.Always : SubViewport.UpdateMode.Disabled;
        _game.SubViewport.SelfModulate = Recomposed ? Colors.Transparent : Colors.White;
        _visibleBounds.Clear();
        if (!Recomposed)
        {
            if(_bitmapMirrors.Count>0)MirrorBitmaps(Array.Empty<CanvasItem>());
            ReaderTop=0;return;
        }

        float cover = Math.Max(_size.X / 1280, _size.Y / 720);
        Vector2 origin = (_size - new Vector2(1280, 720) * cover) / 2;
        Vector2 shake = _game.SubViewport.Position * (_size.X / 1280);
        // Framing belongs to EACH displayed texture, not BgInfo.Type. Scripts
        // can change the next scene's type while an old CG is still fading out.
        // Keeping a single compositor lets the authored mask blend the outgoing
        // portrait scene and the fully framed incoming CG without a desktop flash.
        void Background(Wa2Image source, ColorRect target)
        {
            Mirror(target, source, 1, shake);
            target.Size = _size;
            var mat = (ShaderMaterial)target.Material;
            SetParameter(mat,"screen_size", _size);
            SetParameter(mat,"soft_surround", _softBackdrop);
            Rect2 Frame(Texture2D texture)
            {
                return IsIllustration(texture) ? new Rect2(_game.Position, new Vector2(1280, 720) * _game.Scale) :
                    new Rect2(origin, new Vector2(1280, 720) * cover);
            }
            var current = Frame(source.GetCurTexture()); var next = Frame(source.GetNextTexture());
            SetParameter(mat,"cur_rect", new Vector4(current.Position.X, current.Position.Y, current.Size.X, current.Size.Y));
            SetParameter(mat,"next_rect", new Vector4(next.Position.X, next.Position.Y, next.Size.X, next.Size.Y));
        }
        Background(_game.BgTexture, _background);
        Background(_game.MaskTexture, _mask);
        _mask.ZIndex=_game.MaskTexture.ZIndex;
        // An authored mask can introduce a fitted CG over a full-height scene.
        // Fade the departing scene out of the exposed margins during the same
        // tween, so the new surround is already in place when the mask commits.
        bool fittedMaskCg=_softBackdrop && _game.MaskTexture.Visible && _game.MaskTexture.GetCurTexture()==null &&
            IsIllustration(_game.MaskTexture.GetNextTexture());
        var maskMaterial=(ShaderMaterial)_mask.Material;
        float marginOpacity=fittedMaskCg?1-maskMaterial.GetShaderParameter("blend").AsSingle():1;
        var cgRect=fittedMaskCg?maskMaterial.GetShaderParameter("next_rect").AsVector4():Vector4.Zero;
        var stageMaterial=(ShaderMaterial)_background.Material;
        SetParameter(stageMaterial,"incoming_cg_rect",cgRect);
        SetParameter(stageMaterial,"outgoing_margin_opacity",marginOpacity);
        MirrorBitmaps(bitmaps);

        // Preserve the game's overlap order, including when sprites first arrive
        // in a different order. The cast remains between back/front weather.
        if (_game.CharGroup is CanvasItem group)
        {
            _cast.ZIndex = group.ZIndex; _cast.Modulate = group.Modulate;
            _cast.SelfModulate = group.SelfModulate; _cast.Visible = group.Visible;
        }
        foreach (var mirror in _portraits.Values) mirror.Hide();
        // All poses use the same portrait band. Each source silhouette fits
        // proportionally, independent of the number of other visible actors.
        float castTop = Math.Max(_top+12,_size.Y*.15f), castBottom = _size.Y*.68f;
        float castOffset=Wa2PhoneOptions.PortraitOffset(_game.Prefs,"portrait_scene_y",true,44,"cast");
        castOffset=Math.Clamp(castOffset,_top+12-castTop,Math.Max(_top+12-castTop,_size.Y*.82f-castBottom));
        castTop+=castOffset;castBottom+=castOffset;
        float topFeather = Math.Clamp(_size.Y*.023f,10,24);
        var castBand = new Rect2(0,castTop,_size.X,Math.Max(1,castBottom-castTop));
        if(MovableCast)
            castBand=_game.Prefs.Placement.Transform(castBand,new Rect2(0,_top,_size.X,_size.Y-_top),_size,"cast");
        castTop=castBand.Position.Y;castBottom=castBand.End.Y;
        CastPlacementBand=castBand;
        ReaderTop = _size.Y * .66f+castOffset;
        for (int n = 0; n < visible.Length; n++)
        {
            var (source, index) = visible[n];
            if (!_portraits.TryGetValue(source, out var mirror))
            {
                mirror = MakePlane();
                var portraitMaterial = new ShaderMaterial { Shader = GD.Load<Shader>("res://shader/phone_portrait.gdshader") };
                portraitMaterial.SetShaderParameter("background_light",sceneLight);
                mirror.Material = portraitMaterial;
                // Same draw order as the game, even where two portraits overlap.
                _cast.AddChild(mirror); _portraits[source] = mirror;
            }
            _cast.MoveChild(mirror, n);
            mirror.ZIndex = source.ZIndex;
            float slot = Wa2Def.CharPos[index];
            float centerX = castBand.Position.X + castBand.Size.X * Mathf.Clamp(.5f+slot/960f,.13f,.87f);
            var current = source.GetCurTexture();
            var next = source.GetNextTexture();
            (Rect2 bounds,Vector2 origin,float zoom,float shift) Frame(Texture2D pose,Vector2 authoredScale,Vector2 offset)
            {
                if(pose==null)return (default,Vector2.Zero,1,0);
                float shift=-HeadCenter(pose)-slot;
                // Fit the texture itself, then let authored offsets and
                // zoom move it inside the band during the original blend.
                Rect2 neutral=InkBounds(pose);
                Rect2 ink=PortraitInk(pose,authoredScale,offset,shift);
                float firstInkY=castTop+(pose.HasMeta("wa2_crop_top")?0:topFeather);
                float zoom=Math.Min(Math.Max(1,castBottom-firstInkY)/Math.Max(1,neutral.Size.Y),
                    castBand.Size.X*.90f/Math.Max(1,neutral.Size.X));
                float y=firstInkY-neutral.Position.Y*zoom+shake.Y;
                var origin=new Vector2(centerX+shake.X,y);
                return (new Rect2(origin+ink.Position*zoom,ink.Size*zoom),origin,zoom,shift);
            }
            var outgoing=Frame(current,source.GetCurScale(),source.GetCurOffset());
            var incoming=Frame(next,source.GetNextScale(),source.GetNextOffset());
            var screenInk=current==null ? incoming.bounds : next==null ? outgoing.bounds : outgoing.bounds.Merge(incoming.bounds);
            var plane=screenInk.Grow(2).Intersection(castBand);
            if(!plane.HasArea())continue;
            mirror.Size=plane.Size;
            var material=(ShaderMaterial)mirror.Material;
            SetParameter(material,"incoming_cg_rect",cgRect);
            SetParameter(material,"outgoing_margin_opacity",marginOpacity);
            if(fittedMaskCg)SetParameter(material,"plane_origin",plane.Position);
            SetParameter(material,"draw_size",plane.Size);
            SetParameter(material,"cast_y",new Vector4(plane.Position.Y-castTop,topFeather,castBand.Size.Y,
                Math.Clamp(_size.Y*.065f,26,58)));
            SetParameter(material,"cur_draw_offset",plane.Position-outgoing.origin);
            SetParameter(material,"next_draw_offset",plane.Position-incoming.origin);
            SetParameter(material,"cur_draw_scale",outgoing.zoom);
            SetParameter(material,"next_draw_scale",incoming.zoom);
            SetParameter(material,"cur_shift",outgoing.shift);
            SetParameter(material,"next_shift",incoming.shift);
            Mirror(mirror,source,1,plane.Position);
            _visibleBounds.Add(screenInk.Intersection(castBand));
        }

        // Weather is a visual layer; mirror its settings without restarting or
        // modifying the particles in the original save/render viewport.
        foreach (var stale in _weather.Keys.Where(p => !IsInstanceValid(p) || p.IsQueuedForDeletion()).ToArray())
        {
            _weather[stale].QueueFree(); _weather.Remove(stale);
        }
        foreach (var weather in _game.Viewport.GetChildren().OfType<GpuParticles2D>().Where(p => !p.IsQueuedForDeletion()))
        {
            if (!_weather.TryGetValue(weather, out var particles))
            {
                particles = new GpuParticles2D { Emitting = false };
                _scene.AddChild(particles); _weather[weather] = particles;
            }
            particles.Visible = weather.Visible;
            particles.ProcessMaterial = weather.ProcessMaterial;
            particles.Material = weather.Material;
            particles.Texture = weather.Texture;
            if (particles.Amount != weather.Amount) particles.Amount = weather.Amount;
            particles.Lifetime = weather.Lifetime;
            particles.SpeedScale = weather.SpeedScale;
            particles.Explosiveness = weather.Explosiveness;
            particles.FixedFps = weather.FixedFps;
            particles.Interpolate = weather.Interpolate;
            particles.FractDelta = weather.FractDelta;
            particles.Emitting = weather.Emitting;
            particles.ZIndex = weather.ZIndex;
            particles.Position = origin + weather.Position * cover + shake;
            particles.Scale = weather.Scale * cover;
            particles.Modulate = weather.Modulate;
            particles.VisibilityRect = weather.VisibilityRect;
        }
        _rain.SpriteFrames = _game.Rain.SpriteFrames;
        _rain.ZIndex = _game.Rain.ZIndex;
        _rain.Animation = _game.Rain.Animation;
        _rain.SetFrameAndProgress(_game.Rain.Frame, _game.Rain.FrameProgress);
        _rain.Visible = _game.Rain.Visible;
        _rain.Position = origin + _game.Rain.Position * cover + shake;
        _rain.Scale = _game.Rain.Scale * cover;
        _rain.Modulate = _game.Rain.Modulate;
    }

#if DEBUG
    public string BackdropProbeHash()
    {
        using var image = _backdropSource.GetTexture().GetImage();
        return Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(image.GetData()));
    }
    public void PrepareSceneProbe(int count, bool illustration)
    {
        _game.HideVideo(); _game.Reset(); _game.SetProcess(false);
        _game.UiMgr.OpenGame();
        _game.BgInfo.Type = illustration ? 1 : 0;
        _game.BgTexture.SetCurTexture(Wa2Resource.GetTgaImage(illustration ?
            Wa2Resource.FileDic.Keys.Where(k => k.StartsWith("v") && k.EndsWith(".tga")).OrderBy(k => k).First() : "B102210.tga"));
        _game.BgTexture.Show();
        _game.MaskTexture.Reset();
        for (int n = 0; n < count; n++)
        {
            string prefix = n == 0 ? "kaz" : "set";
            string path = Wa2Resource.FileDic.Keys.Where(k => k.StartsWith(prefix) && k.EndsWith(".tga")).OrderBy(k => k).First();
            var sprite = _game.Chars[count == 1 ? 1 : n * 2];
            sprite.SetCurTexture(Wa2Resource.GetTgaImage(path)); sprite.Show();
            if (DisplayServer.GetName() != "headless") {
                using var original = sprite.GetCurTexture().GetImage();
                original?.SavePng("res://build/phone-source-" + prefix + ".png");
            }
            GD.Print("PHONE_PORTRAIT_PROBE " + path);
        }
    }
    public Godot.Collections.Dictionary InspectPresentation() => new() {
        ["recomposed"] = Recomposed, ["screen"] = _size,
        ["portrait_count"] = _portraits.Values.Count(p => p.IsVisibleInTree()),
        ["bitmap_count"] = _bitmapMirrors.Values.Count(p => p.IsVisibleInTree()),
        ["original_viewport"] = _game.Viewport.GetVisibleRect().Size,
        ["uniform_portraits"] = _portraits.Values.All(p => Mathf.IsEqualApprox(p.Scale.X, p.Scale.Y)),
        ["authored_draw_order"] = _portraits.Where(p => p.Key.Visible && p.Value.Visible).OrderBy(p => p.Key.GetIndex())
            .Select(p => p.Value.GetIndex()).SequenceEqual(_portraits.Where(p => p.Key.Visible && p.Value.Visible)
                .Select(p => p.Value.GetIndex()).OrderBy(i => i)),
        ["weather_layers"] = _weather.Count,
        ["reader_top"] = ReaderTop,
        ["current_frame"] = Recomposed ? ((ShaderMaterial)_background.Material).GetShaderParameter("cur_rect") :
            new Vector4(_game.Position.X,_game.Position.Y,1280*_game.Scale.X,720*_game.Scale.Y),
        ["backdrop_visible"] = _ambient.Visible,
        ["backdrop_rendering"] = _blurViewport.RenderTargetUpdateMode != SubViewport.UpdateMode.Disabled ||
            _horizontalViewport.RenderTargetUpdateMode != SubViewport.UpdateMode.Disabled ||
            _backdropSource.RenderTargetUpdateMode != SubViewport.UpdateMode.Disabled,
        ["bounds"] = new Godot.Collections.Array<Rect2>(_visibleBounds) };
    public Rect2 InspectPortraitFrame(int slot) =>
        _portraits.TryGetValue(_game.Chars[slot],out var actor) && actor.IsVisibleInTree()
            ? new Rect2(actor.Position,actor.Size) : default;
    public void ExportThemeProbe() => Wa2PhoneTheme.Export(ProjectSettings.GlobalizePath("res://build/phone-theme"));
    public void FadeProbe(float progress)
    {
        _game.BgInfo.Type = 0; // Next scene type changes before the old CG leaves.
        if (_game.BgTexture.GetNextTexture() == null)
        {
            using var black = Image.CreateEmpty(1280, 720, false, Image.Format.Rgba8);
            black.Fill(Colors.Black);
            var texture = ImageTexture.CreateFromImage(black); texture.ResourceName = "b-test-black";
            _game.BgTexture.SetNextTexture(texture);
        }
        ((ShaderMaterial)_game.BgTexture.Material).SetShaderParameter("fead_weight", 0.5f);
        _game.BgTexture.SetBlend(progress);
    }
#endif
}
