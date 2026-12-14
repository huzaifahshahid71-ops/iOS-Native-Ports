// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using GDict=Godot.Collections.Dictionary;

public partial class Wa2PhoneUi
{
    // Exercise the same per-frame layout method used on iOS. Only run in a
    // marked isolated fixture while there is a live passage below Options.
    public GDict InspectHudPlacements()
    {
        if(!Wa2UiInspection.Enabled || _hudEditor==null)throw new InvalidOperationException("Open the placement editor in a story fixture.");
        var game=Wa2EngineMain.Engine;
        var p=game.Prefs;
        int hand=p.GetConfig("dock_left_handed"),quick=p.GetConfig("dock_quick_shortcuts"),portraits=p.GetConfig("hide_character_portraits");
        bool demo=game.DemoMode;
        int count=0;
        var failures=new Godot.Collections.Array<string>();
        void Check(bool ok,string text){if(!ok && !failures.Contains(text))failures.Add(text);}
        try{
            foreach(var size in new[]{new Vector2(440,956),new Vector2(844,390),new Vector2(320,568),new Vector2(667,375),new Vector2(390,844),new Vector2(956,440),new Vector2(768,1024),new Vector2(1024,768),new Vector2(834,1194),new Vector2(1194,834)})
            foreach(bool book in new[]{false,true})
            foreach(bool composed in new[]{false,true})
            foreach(int left in new[]{0,1})
            foreach(int shortcuts in new[]{0,1})
            foreach(var style in Enum.GetValues<Wa2DockStyle>())
            {
                bool tablet = Math.Min(size.X, size.Y) >= 768;
                bool bezel = Math.Min(size.X, size.Y) <= 375;
                var m=new GDict {["width"]=size.X,["height"]=size.Y,["safeTop"]=tablet?24:bezel?0:size.Y>size.X?59:0,["safeBottom"]=bezel?0:tablet?20:34,
                    ["safeLeft"]=!tablet && !bezel && size.X>size.Y?54:0,["safeRight"]=!tablet && !bezel && size.X>size.Y?54:0,["phone"]=!tablet,["fullScreenText"]=book,
                    ["portraitReflow"]=composed,["motionEnabled"]=false,["softBackdrop"]=true};
                float art=Math.Min(size.X,size.Y*16/9);m["artWidth"]=art;m["x"]=(size.X-art)/2;m["y"]=(size.Y-art*9/16)/2;
                p.SetConfig("dock_left_handed",left);p.SetConfig("dock_quick_shortcuts",shortcuts);
                p.Placement.PreviewDockStyle=(int)style;
                p.Placement.Reset(size);
                Layout(m,game);
                foreach(int direction in new[]{-1,1}){
                    string group=book?"reader":"dialogue";
                    var readerBefore=SharedReader.InputRect;
                    p.Placement.Move(size,"dock",new Vector2(direction*60,-size.Y*.54f));
                    Layout(m,game);
                    Check(SharedReader.InputRect.IsEqualApprox(readerBefore),"reader moved with dock "+size+" "+style);
                    var dock=SharedDock.InputRect;
                    p.Placement.Move(size,group,new Vector2(direction*40,-size.Y*.12f));
                    p.Placement.Resize(size,group,new Vector2(.88f,.9f));
                    Layout(m,game);
                    Check(SharedDock.InputRect.IsEqualApprox(dock),"dock moved with reader "+size+" "+style);
                    Check(SharedReader.InputRect.Size.X>60 && SharedReader.InputRect.Size.Y>20,"reader collapsed "+size);
                    Check(dock.Position.Y<_safeArea.GetCenter().Y,"dock cannot reach top half "+size+" "+style);
                    Check(SharedReader.InputRect.Intersects(_safeArea),"unreachable reader "+size);
                    p.Placement.ResetElement(size,group);
                    Layout(m,game);
                    count++;
                }
                p.Placement.Reset(size);
            }
            var placement=p.Placement;
            var portrait=new Vector2(440,956);
            var landscape=new Vector2(844,390);
            placement.Reset(portrait);
            placement.Reset(landscape);
            placement.Move(portrait,"dialogue",new Vector2(0,-48));
            placement.Move(landscape,"reader",new Vector2(26,0));
            Check(placement.Offset(portrait,"reader")==Vector2.Zero && placement.Offset(landscape,"dialogue")==Vector2.Zero,"independent orientations and reader types");
            Check(placement.Offset(portrait/2,"dialogue").IsEqualApprox(new Vector2(0,-24)),"proportional resizing");
            placement.Resize(portrait,"dialogue",new Vector2(.8f,1.1f));
            placement.Finish(true);
            placement.Reload();
            placement.Begin();
            Check(placement.Offset(portrait,"dialogue").IsEqualApprox(new Vector2(0,-48)) && placement.Offset(landscape,"reader").IsEqualApprox(new Vector2(26,0)),"saved positions reload");
            Check(placement.Factor(portrait,"dialogue").IsEqualApprox(new Vector2(.8f,1.1f)),"saved sizes reload");
            placement.Move(portrait,"dock",new Vector2(12,-80));
            placement.ResetElement(portrait,"dialogue");
            Check(placement.Factor(portrait,"dialogue")==Vector2.One && placement.Offset(portrait,"dock").IsEqualApprox(new Vector2(12,-80)),"reset single element");
            placement.Reset(portrait);
            Check(placement.Offset(landscape,"reader").IsEqualApprox(new Vector2(26,0)),"orientation-only reset");
            placement.ResetAll();
            Check(placement.Offset(landscape,"reader")==Vector2.Zero,"global reset both orientations");
            placement.Finish(false);
            placement.Begin();
            Check(placement.Offset(portrait,"dialogue").IsEqualApprox(new Vector2(0,-48)),"cancel restores draft");
            var panel=new Rect2(20,40,240,240);
            var limits=new Rect2(10,20,290,310);
            placement.Move(portrait,"dialogue",new Vector2(-10000,10000));
            var reachable=placement.Transform(panel,limits,portrait,"dialogue").Intersection(limits);
            Check(reachable.Size.X>=44 && reachable.Size.Y>=44,"offscreen panel remains reachable");
            game.DemoMode=true;
            var viewport=new Vector2(440,956);
            ConfigureSharedDock(game,viewport,new Rect2(0,50,440,870),new Rect2(0,300,440,247));
            Check(SharedDock.Visible,"editing shows dock during forced playback");
            placement.Finish(false);
            ConfigureSharedDock(game,viewport,new Rect2(0,50,440,870),new Rect2(0,300,440,247));
            Check(!SharedDock.Visible,"forced playback dock hidden outside editor");
            placement.Begin();
        }finally{
            game.DemoMode=demo;
            p.SetConfig("dock_left_handed",hand);p.SetConfig("dock_quick_shortcuts",quick);p.SetConfig("hide_character_portraits",portraits);
            p.Placement.PreviewDockStyle=null;
        }
        return new GDict {["layouts"]=count,["failures"]=failures};
    }
}
#endif
