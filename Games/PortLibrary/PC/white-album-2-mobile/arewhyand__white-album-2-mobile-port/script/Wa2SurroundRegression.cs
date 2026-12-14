// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using System.Linq;
using System.Threading.Tasks;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2PhoneStage
{
    // Exercise the real three-viewport cache, not just its shaders. All images
    // are synthetic; no game archive is required or uploaded to hosted tests.
    public async void VerifySurroundPipeline()
    {
        var checks = new GDict();
        var game = new Wa2EngineMain();
        T Own<T>(T node) where T : Node { game.AddChild(node); return node; }
        ImageTexture Texture(string name, Color color, bool field = false) {
            using var image = Image.CreateEmpty(1280,720,false,Image.Format.Rgba8);
            image.Fill(color);
            var texture = ImageTexture.CreateFromImage(image); texture.ResourceName = name;
            if (field) {
                using var small = Image.CreateEmpty(4,4,false,Image.Format.Rgba8); small.Fill(color);
                texture.SetMeta("wa2_surround",ImageTexture.CreateFromImage(small));
            }
            return texture;
        }
        Wa2Image Plane() => Own(new Wa2Image { Size = new Vector2(1280,720), Material = new ShaderMaterial {
            Shader = GD.Load<Shader>("res://shader/mask.gdshader") } });
        async Task Settle() { for (int n=0;n<8;n++) await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame); }
        Color Pixel(int x=128,int y=72) { using var image=_blurViewport.GetTexture().GetImage(); return image.GetPixel(x,y); }
        void Check(bool ok,string name) { checks[name]=ok; GD.Print("PIPELINE ",name,"=",ok); }
        try {
            // Deliberately keep this fixture engine outside the tree: its VM,
            // archive loader and audio are not part of the rendering test.
            game.VideoPlayer=Own(new VideoPlayback()); game.BmpContainer=Own(new Control());
            game.SubViewport=Own(new SubViewportContainer()); game.Viewport=Own(new SubViewport());
            game.UiMgr=Own(new Wa2UiMgr()); game.UiMgr.UICalender=Own(new UICalender { Visible=false });
            game.CharGroup=Own(new Control()); game.Chars=Array.Empty<Wa2Image>();
            game.Rain=Own(new AnimatedSprite2D { Visible=false, SpriteFrames=new SpriteFrames() });
            game.BgTexture=Plane(); game.MaskTexture=Plane(); game.State=Wa2EngineMain.GameState.GAME;
            game.Scale=Vector2.One*(440f/1280); game.Position=new Vector2(0,160);
            game.SetFBColor(new Color(.5f,.5f,.5f));
            game.BgTexture.SetCurTexture(Texture("b-orange-sky",new Color(.9f,.45f,.1f)));
            Configure(game,new Vector2(440,700),44,false,false,true,false);
            await Settle(); var orange=Pixel();
            Check(_ambient.Visible && orange.R>.8f && orange.G>.35f,"ordinary opening background reaches the soft surround");
            Check(_blurViewport.RenderTargetUpdateMode==SubViewport.UpdateMode.Disabled,"settled surround stops offscreen rendering");
            game.SetFBColor(Colors.Black); await Settle(); var tinted=Pixel();
            Check(tinted.R<orange.R*.55f,"global scene tint refreshes a settled backdrop");
            game.SetFBColor(new Color(.5f,.5f,.5f)); await Settle();
            Check(Math.Abs(Pixel().R-orange.R)<.03f,"surround recovers after the global tint clears");
            game.BgTexture.SetNextTexture(Texture("v-synthetic",new Color(.15f,.6f,.35f),true));
            ((ShaderMaterial)game.BgTexture.Material).SetShaderParameter("fead_weight",.5f);
            game.BgTexture.SetBlend(.5f); await Settle(); var mixed=Pixel();
            Check(mixed.R<orange.R-.2f && mixed.G>orange.G,"ordinary background crossfades into the CG color field");
            game.BgTexture.SetCurTexture(game.BgTexture.GetNextTexture()); game.BgTexture.SetNextTexture(null); game.BgTexture.SetBlend(0);
            Configure(game,new Vector2(440,700),44,false,true,true,false); await Settle();
            Check(Recomposed && _ambient.Visible && Pixel().G>.5f,"experimental portrait retains the CG surround");
            game.BgTexture.SetNextTexture(Texture("b-black",Colors.Black)); game.BgTexture.SetBlend(1); await Settle();
            Check(Pixel().R<.01f && Pixel().G<.01f,"outgoing CG and surround reach black together");
            game.BgTexture.SetCurTexture(Texture("b-orange-sky",new Color(.9f,.45f,.1f))); game.BgTexture.SetNextTexture(null); game.BgTexture.SetBlend(0);
            game.MaskTexture.SetNextTexture(Texture("v-fitted-mask",Colors.Green,true));
            game.MaskTexture.SetBlend(.75f);await Settle();
            Check(Math.Abs(((ShaderMaterial)_background.Material).GetShaderParameter("outgoing_margin_opacity").AsSingle()-.25f)<.01f,
                "a fitted CG wipe reveals its surrounding color field before committing");
            game.MaskTexture.SetNextTexture(null);game.MaskTexture.SetBlend(0);
            Configure(game,new Vector2(440,700),44,false,false,false,false); await Settle();
            Check(!_ambient.Visible && _blurViewport.RenderTargetUpdateMode==SubViewport.UpdateMode.Disabled,"plain letterbox disables the extra rendering passes");
            Configure(game,new Vector2(900,400),0,false,false,true,false); await Settle();
            Check(_ambient.Visible && Pixel().R>.8f,"rotation and re-enabling surround refreshes its image");
            var overlay=Own(new Control());
            overlay.Reparent(game.BmpContainer);
            Configure(game,new Vector2(440,700),44,false,true,true,false); await Settle();
            Check(!Recomposed && _ambient.Visible && Pixel().R>.8f,"scripted overlays keep the original scene and soft surround");
            game.MaskTexture.SetNextTexture(Texture("v-incoming",Colors.Green,true));
            overlay.Hide();await Settle();
            Check(!Recomposed,"authored fallback holds through an incoming CG");
            game.BgTexture.SetCurTexture(game.MaskTexture.GetNextTexture());game.MaskTexture.SetNextTexture(null);
            game.BgTexture.SetNextTexture(Texture("b-restored",Colors.DarkOrange));
            await Settle();
            Check(!Recomposed,"authored fallback holds through an outgoing CG");
            game.BgTexture.SetCurTexture(game.BgTexture.GetNextTexture());game.BgTexture.SetNextTexture(null);
            overlay.Hide();await Settle();
            Check(Recomposed,"a hidden script overlay does not pin portrait to the authored frame");
            var prop=new Wa2Sprite {Texture=Texture("scripted-prop",Colors.White),Position=new Vector2(150,124),
                Modulate=new Color(1,1,1,.35f),ZIndex=14};
            game.BmpContainer.AddChild(prop);await Settle();
            Check(Recomposed && _bitmapMirrors.TryGetValue(prop,out var rendered) && rendered.Visible &&
                rendered.Modulate.A==prop.Modulate.A && rendered.Texture==prop.Texture &&
                rendered.Position.IsEqualApprox(game.Position+prop.Position*game.Scale),"a scripted prop retains its pose, opacity and position without switching framing");
            prop.SetMode(6);await Settle();
            Check(!Recomposed,"a full-scene bitmap mask retains authored compositing");
            prop.QueueFree();await Settle();
            Check(Recomposed && !_bitmapMirrors.Keys.Any(sprite=>IsInstanceValid(sprite)),"portrait recomposes after a scripted mask leaves");
        } catch(Exception ex) { GD.PrintErr(ex); checks["exception"]=false; }
        finally { _game=null; game.Free(); Wa2EngineMain.Engine=null; }
        System.IO.File.WriteAllText(ProjectSettings.GlobalizePath("res://build/surround-pipeline.json"),Json.Stringify(checks,"  "));
        GetTree().Quit(checks.Values.All(v=>v.AsBool())?0:1);
    }
}
#endif
