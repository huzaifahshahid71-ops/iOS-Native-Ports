// SPDX-License-Identifier: Apache-2.0
using Godot;
using System.Linq;

// The aura inherits the target's transform, opacity and scroll clipping.
internal sealed class Wa2ControllerFocusLight
{
    private const float TransitionSeconds = .12f;
    private static StyleBoxEmpty _emptyFocus;
    private static Shader _shader;
    private readonly ColorRect _aura;
    private readonly Texture2D _originalFocusTexture;
    private readonly StyleBox _originalFocusStyle;
    private Texture2D _artwork;
    private Rect2 _bounds;
    private float _level;
    private bool _restored;

    private bool IsButtonRow => Target is Wa2SettingFocus { HighlightFrame:false, Key:not "quick" };

    public BaseButton Target { get; }
    public bool Visible => GodotObject.IsInstanceValid(Target) && Target.IsVisibleInTree() &&
        !Target.Disabled && !Target.IsQueuedForDeletion();

    public Wa2ControllerFocusLight(BaseButton target,bool preserveFocusStyle=false)
    {
        Target = target;
        _restored=preserveFocusStyle;
        if (!preserveFocusStyle && target is TextureButton textureButton)
        {
            _originalFocusTexture = textureButton.TextureFocused;
            textureButton.TextureFocused = null;
        }
        else if (!preserveFocusStyle && target is Button button)
        {
            if (button.HasThemeStyleboxOverride("focus"))
                _originalFocusStyle = button.GetThemeStylebox("focus");
            _emptyFocus ??= new StyleBoxEmpty();
            button.AddThemeStyleboxOverride("focus", _emptyFocus);
        }
        _aura = CreateAura();
        UpdateArtwork(ArtworkBounds());
    }

    private ColorRect CreateAura()
    {
        _shader ??= GD.Load<Shader>("res://shader/controller_focus.gdshader");
        var material = new ShaderMaterial { Shader = _shader };
        if (Target is Wa2SettingFocus { HighlightFrame:true })
            material.SetShaderParameter("intensity", .20f);
        var aura = new ColorRect
        {
            Name = "ControllerAura",
            MouseFilter = Control.MouseFilterEnum.Ignore,
            ShowBehindParent = true,
            Material = material
        };
        Target.AddChild(aura);
        return aura;
    }

    public bool Step(float elapsed, bool selected)
    {
        if (!Visible) return false;
        var normalArt = (Target as TextureButton)?.TextureNormal;
        var bounds = ArtworkBounds();
        if (_bounds != bounds || normalArt != _artwork) UpdateArtwork(bounds);
        float next = Mathf.MoveToward(_level, selected ? 1 : 0, elapsed / TransitionSeconds);
        if (next != _level)
        {
            _level = next;
            float opacity = Mathf.SmoothStep(0, 1, next);
            ((ShaderMaterial)_aura.Material).SetShaderParameter("strength", opacity);
        }
        return selected || _level > 0;
    }

    private Rect2 ArtworkBounds()
    {
        if (Target is not Wa2SettingFocus { HighlightFrame: false } row) return ButtonArtworkBounds(Target);

        // The row's navigation bounds also include its caption and hit areas.
        // Place the light over the rendered controls independently.
        Rect2? bounds = null;
        var fromGlobal = row.GetGlobalTransform().AffineInverse();
        foreach (var choice in row.Choices)
        {
            if (!GodotObject.IsInstanceValid(choice) || !choice.IsVisibleInTree()) continue;
            Include(fromGlobal * choice.GetGlobalTransform() * ButtonArtworkBounds(choice));
        }
        if (row.Meter?.IsVisibleInTree() == true) Include(fromGlobal * row.Meter.GetGlobalRect());
        return bounds ?? new Rect2(Vector2.Zero, row.Size);

        void Include(Rect2 area)
        {
            if (area.HasArea()) bounds = bounds?.Merge(area) ?? area;
        }
    }

    private static Rect2 ButtonArtworkBounds(BaseButton target)
    {
        var plate = target.GetChildren().OfType<Wa2MobileSettingsButtonArt>().FirstOrDefault();
        if (plate != null) return new Rect2(plate.Position + plate.PlateBounds.Position, plate.PlateBounds.Size);

        var size = target.Size;
        if (target is not TextureButton { TextureNormal: { } artwork } button) return new Rect2(Vector2.Zero, size);
        Vector2 sourceSize = artwork.GetSize();
        var drawnSize = button.StretchMode switch
        {
            TextureButton.StretchModeEnum.Keep or TextureButton.StretchModeEnum.KeepCentered => sourceSize,
            TextureButton.StretchModeEnum.KeepAspect or TextureButton.StretchModeEnum.KeepAspectCentered =>
                sourceSize * Mathf.Min(size.X / sourceSize.X, size.Y / sourceSize.Y),
            _ => size
        };
        drawnSize = drawnSize.Clamp(Vector2.One, size.Max(Vector2.One));
        var origin = button.StretchMode is TextureButton.StretchModeEnum.Keep or TextureButton.StretchModeEnum.KeepAspect
            ? Vector2.Zero : (size - drawnSize) / 2;
        return new Rect2(origin, drawnSize);
    }

    private void UpdateArtwork(Rect2 bounds)
    {
        _bounds = bounds;
        _artwork = (Target as TextureButton)?.TextureNormal;
        var artSize = bounds.Size.Max(Vector2.One);
        bool trace = _artwork != null && artSize.X <= 2.0f * artSize.Y && artSize.Y <= 64;
        float reach = IsButtonRow ? Mathf.Clamp(7 + artSize.Y * .35f, 13, 20)
            : Mathf.Clamp(artSize.Y * .25f, 5, 12);
        var spread = new Vector2(trace ? reach : reach * 1.6f, reach);
        _aura.Position = bounds.GetCenter() - artSize / 2 - spread;
        _aura.Size = artSize + 2 * spread;
        var material = (ShaderMaterial)_aura.Material;
        material.SetShaderParameter("art_size", artSize);
        material.SetShaderParameter("spread", spread);
        material.SetShaderParameter("trace_artwork", trace);
        float weight=Target switch {
            Wa2QuickSaveCard or Wa2SettingFocus {Key:"quick"}=>.52f,
            Wa2SettingFocus {HighlightFrame:false,Choices.Length:1}=>.64f,
            Wa2Button button when button.HasNode("ControllerButtonIcon")=>.64f,
            _=>1f
        };
        material.SetShaderParameter("weight",weight);
        if (!trace) return;

        var atlas = _artwork as AtlasTexture;
        var texture = atlas?.Atlas ?? _artwork;
        var region = atlas?.Region ?? new Rect2(Vector2.Zero, texture.GetSize());
        material.SetShaderParameter("artwork", texture);
        var origin = (region.Position + Vector2.One * .5f) / texture.GetSize();
        var extent = (region.Size - Vector2.One) / texture.GetSize();
        material.SetShaderParameter("atlas_region", new Vector4(origin.X, origin.Y, extent.X, extent.Y));
    }

    public void RestoreFocusStyle()
    {
        if (_restored || !GodotObject.IsInstanceValid(Target)) return;
        _restored = true;
        if (Target is TextureButton textureButton && textureButton.TextureFocused == null)
            textureButton.TextureFocused = _originalFocusTexture;
        else if (Target is Button button && button.GetThemeStylebox("focus") == _emptyFocus)
        {
            if (_originalFocusStyle == null) button.RemoveThemeStyleboxOverride("focus");
            else button.AddThemeStyleboxOverride("focus", _originalFocusStyle);
        }
    }

    public void Remove()
    {
        RestoreFocusStyle();
        if (!GodotObject.IsInstanceValid(_aura)) return;
        _aura.Hide();
        _aura.GetParent()?.RemoveChild(_aura);
        _aura.QueueFree();
    }
}
