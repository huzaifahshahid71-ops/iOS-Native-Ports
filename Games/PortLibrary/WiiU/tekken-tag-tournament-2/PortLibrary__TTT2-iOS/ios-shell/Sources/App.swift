import SwiftUI
import UniformTypeIdentifiers
import GameController
import UIKit

@main struct TTT2Shell: App {
    var body: some Scene { WindowGroup { Launcher().preferredColorScheme(.dark) } }
}
struct Launcher: View {
    @StateObject private var pad = ControllerModel()
    @Environment(\.scenePhase) private var phase
    @AppStorage("pad.opacity") private var opacity=0.78
    @AppStorage("pad.scale") private var scale=1.0
    @AppStorage("pad.inset") private var inset=0.0
    @AppStorage("pad.autoHide") private var autoHide=true
    @AppStorage("pad.idleHide") private var idleHide=false
    @AppStorage("pad.idleSeconds") private var idleSeconds=5.0
    @AppStorage("pad.sticksHidden") private var sticksHidden=false
    @AppStorage("gpu.resolution") private var resolution="720"
    @AppStorage("gpu.fps") private var fps="60"
    @AppStorage("gpu.shadows") private var shadows="Full"
    @AppStorage("gpu.fxaa") private var fxaa=true
    @AppStorage("gpu.bloom") private var bloom=true
    @AppStorage("gpu.dof") private var dof=true
    @AppStorage("gpu.shafts") private var shafts=true
    @AppStorage("gpu.haze") private var haze=true
    @AppStorage("gpu.weather") private var weather=false
    @AppStorage("gpu.hud") private var hud=false
    @AppStorage("audio.volume") private var volume=1.0
    #if TTT2_ENGINE
    @State private var gameURL: URL?
    @State private var running=false
    @State private var started=false
    @AppStorage("engine.memorySaver") private var memorySaver=true
    #endif
    @State private var pick=false
    @State private var busy=false
    @State private var status="Import your own European Wii U game (update v16)."
    @State private var filename=""
    @State private var preview=false
    @State private var settings=false
    @State private var forceHidden=false
    @State private var clock=Date()
    private func toggleControls() {
        if hidden { forceHidden=false; if pad.connected {autoHide=false}; pad.reveal() } else { forceHidden=true; pad.clearTouch() }
    }
    private var hidden:Bool { forceHidden || (autoHide && pad.connected) || (idleHide && clock.timeIntervalSince(pad.lastTouch)>idleSeconds && pad.state == PadState()) }
    var body:some View {
        ZStack {
            LinearGradient(colors:[Color(red:0.10,green:0.10,blue:0.17),.black],startPoint:.topLeading,endPoint:.bottomTrailing).ignoresSafeArea()
            #if TTT2_ENGINE
            if running {
                MetalGameView { startEngine() }.ignoresSafeArea()
                if !hidden { VirtualPad(model:pad,config:ControllerLayout(scale:scale,opacity:opacity,inset:inset,hideSticks:sticksHidden)) }
                VStack { HStack { if status != "Engine running" { Text(status).font(.caption).padding(6).background(.black.opacity(0.6)) }; Spacer(); Button { toggleControls() } label: { Image(systemName:"gamecontroller").padding(10) }; Button { settings=true } label: { Image(systemName:"gearshape").padding(10) } }; Spacer() }.padding(8)
            } else { launcherContent }
            #else
            launcherContent
            #endif
        }
        .fileImporter(isPresented:$pick,allowedContentTypes:[.data],allowsMultipleSelection:false){ result in
            switch result {
            case .failure(let e):status=e.localizedDescription
            case .success(let files):
                guard let url=files.first else{return}
                #if TTT2_ENGINE
                gameURL=nil
                #endif
                busy=true; filename=url.lastPathComponent; status="Checking container…"
                Task {
                    let result=await Task.detached(priority:.userInitiated){ () -> (String,Bool) in
                        let access=url.startAccessingSecurityScopedResource()
                        defer { if access {url.stopAccessingSecurityScopedResource()} }
                        do { let c=try DiscProbe.inspect(url); let note=c.format == .wua ? WuaProbe.inspect(url) : c.note; return (c.format.rawValue.uppercased()+" • "+note,c.format == .wua && note.hasPrefix("Validated: ")) }
                        catch { return (error.localizedDescription,false) }
                    }.value
                    status=result.0
                    #if TTT2_ENGINE
                    if result.1 {gameURL=url}
                    #endif
                    busy=false
                }
            }
        }
        .sheet(isPresented:$settings,onDismiss:{pad.reveal()}) { NavigationStack { settingsForm.navigationTitle("Settings").toolbar { ToolbarItem(placement:.confirmationAction){Button("Done"){settings=false}} } } }
        .onReceive(Timer.publish(every:0.25,on:.main,in:.common).autoconnect()){clock=$0
            #if TTT2_ENGINE
            if running { let code=TTT2EngineStatus(); if code==2 {status="Engine running"} else if code<0 {status="Engine error \(code) · reopen app"} else if code==3 {status="Engine exited · reopen app"} }
            #endif
        }
        .onChange(of:phase){_,value in
            if value != .active {pad.clear()}
            #if TTT2_ENGINE
            TTT2SetVolume(value == .active ? Float(volume) : 0)
            UIApplication.shared.isIdleTimerDisabled = running && value == .active
            #endif
        }
        .onChange(of:hidden){_,value in if value {pad.clearTouch()} }
    }
    #if TTT2_ENGINE
    private func startEngine(){
        guard !started,let url=gameURL else{return};started=true
        _=url.startAccessingSecurityScopedResource() // held for this single engine session
        let save=FileManager.default.urls(for:.applicationSupportDirectory,in:.userDomainMask)[0].appendingPathComponent("TTT2/save")
        UIApplication.shared.isIdleTimerDisabled=true
        TTT2SetResolution(Int32(resolution) == 1080 ? 1080 : 720)
        TTT2SetVolume(Float(volume))
        pad.onState={p in TTT2SetPad(p.bits,p.lx,p.ly,p.rx,p.ry)}
        status="Starting engine…"
        let result=url.path.withCString{g in save.path.withCString{s in TTT2StartEngine(g,s,memorySaver ? 1:0)}}
        if result != 0 {status="Start error \(result) · reopen app"}
    }
    #endif
    @ViewBuilder private var launcherContent: some View {
            if preview {
                VStack(spacing:4) {
                    HStack {
                        Button { pad.clear(); preview=false } label:{ Label("Back",systemImage:"chevron.left") }
                        Spacer()
                        Text("CONTROLLER TEST").font(.caption.bold()).tracking(3)
                        Spacer()
                        Button { toggleControls() } label:{ Image(systemName:hidden ? "gamecontroller.fill":"gamecontroller") }
                        Button { pad.clear(); settings=true } label:{ Image(systemName:"gearshape.fill") }
                    }.padding(.horizontal,20)
                    Spacer()
                    Text("INPUT PREVIEW").font(.title.bold())
                    Text(String(format:"VPAD 0x%08X",pad.state.bits)).font(.system(.title2,design:.monospaced)).foregroundStyle(.orange)
                    Text(String(format:"L %.2f, %.2f   R %.2f, %.2f",pad.state.lx,pad.state.ly,pad.state.rx,pad.state.ry)).font(.system(.caption,design:.monospaced))
                    Text(pad.connected ? "Physical controller connected" : "Touch controls enabled").font(.caption).foregroundStyle(.secondary)
                    Spacer()
                    if hidden { Button("Show touch controls"){ forceHidden=false; pad.reveal(); if pad.connected {autoHide=false} } }
                    Text("Runtime not connected · no gameplay yet").font(.caption2).foregroundStyle(.secondary)
                }.padding(.vertical,8)
                if !hidden { VirtualPad(model:pad,config:ControllerLayout(scale:scale,opacity:opacity,inset:inset,hideSticks:sticksHidden)).padding(.top,44) }
            } else {
                HStack(spacing:24) {
                    VStack(alignment:.leading,spacing:8) {
                        Text("PORTLIBRARY").font(.caption.bold()).tracking(5).foregroundStyle(.orange)
                        Text("TEKKEN TAG\nTOURNAMENT 2").font(.system(size:34,weight:.black,design:.rounded))
                        Text("Wii U • iOS v1.0.0").foregroundStyle(.secondary)
                        Text("Native ARM64 • Metal • Local gameplay").font(.caption).foregroundStyle(.secondary)
                    }.frame(maxWidth:.infinity,alignment:.leading)
                    VStack(alignment:.leading,spacing:11) {
                        Button { pick=true } label: { Label("Import Game",systemImage:"doc.badge.plus").frame(maxWidth:.infinity) }.buttonStyle(.borderedProminent).tint(.orange).disabled(busy)
                        Text("WUA • Europe update v16").font(.caption).tracking(2).foregroundStyle(.secondary)
                        if busy { ProgressView() }
                        if !filename.isEmpty { Text(filename).font(.caption.bold()).lineLimit(1) }
                        Text(status).font(.caption).foregroundStyle(.secondary).lineLimit(4)
                        #if TTT2_ENGINE
                        Button("Play Game") { running=true; forceHidden=false; pad.reveal() }.buttonStyle(.borderedProminent).disabled(gameURL == nil || busy)
                        #else
                        Button("Play Game"){}.buttonStyle(.borderedProminent).disabled(true)
                        #endif
                        HStack {
                            Button("Controller Test"){ pad.reveal(); forceHidden=false; preview=true }.buttonStyle(.bordered)
                            Button { settings=true } label:{ Label("Settings",systemImage:"gearshape") }.buttonStyle(.bordered)
                        }
                    }.frame(maxWidth:.infinity,alignment:.leading)
                }.padding(24)
            }
    }
    var settingsForm:some View {
        Form {
            Section("Virtual Controller") {
                Toggle("Auto-hide with physical gamepad",isOn:$autoHide)
                Toggle("Hide when inactive",isOn:$idleHide)
                if idleHide { HStack { Text("Delay: \(Int(idleSeconds))s"); Slider(value:$idleSeconds,in:2...15,step:1) } }
                Toggle("Hide analog sticks",isOn:$sticksHidden)
                HStack { Text("Opacity \(Int(opacity*100))%"); Slider(value:$opacity,in:0.2...1) }
                HStack { Text("Size \(Int(scale*100))%"); Slider(value:$scale,in:0.7...1.15) }
                HStack { Text("Edge inset"); Slider(value:$inset,in:0...32) }
                Button("Reset controller layout"){opacity=0.78;scale=1;inset=0;sticksHidden=false;autoHide=true;idleHide=false;idleSeconds=5}
                Text("Controller inputs use the upstream Wii U VPAD button mapping. Test view is independent of the game runtime.").font(.caption).foregroundStyle(.secondary)
            }
            #if TTT2_ENGINE
            Section("Engine test profile") { Toggle("Memory Saver (restart required)",isOn:$memorySaver).disabled(running); Text("720p / 60 FPS target · experimental renderer · native audio") }
            #endif
            #if TTT2_ENGINE
            Section("Graphics") {
                Picker("Render resolution",selection:$resolution){Text("720p (Recommended)").tag("720");Text("1080p").tag("1080")}.disabled(running)
                Text("60 FPS target • changes apply before starting the game. Actual performance depends on your device.").font(.caption).foregroundStyle(.secondary)
            }
            #else
            Section("Graphics — saved preferences, pending engine") {
                Picker("Resolution",selection:$resolution){ForEach(["360","480","540","720","900","1080"],id:\.self){Text($0+"p").tag($0)}}
                Picker("Frame limit",selection:$fps){Text("30 FPS").tag("30");Text("60 FPS").tag("60")}
                Picker("Shadows",selection:$shadows){ForEach(["Full","Half","Low","Characters","Off"],id:\.self){Text($0).tag($0)}}
                Toggle("FXAA",isOn:$fxaa);Toggle("Bloom",isOn:$bloom);Toggle("Depth of field",isOn:$dof)
                Toggle("Light shafts",isOn:$shafts);Toggle("Heat haze",isOn:$haze);Toggle("Weather",isOn:$weather)
                Toggle("Performance HUD",isOn:$hud)
                Text("Graphics preferences are not yet applied by the engine; the test profile uses 720p/60.").font(.caption).foregroundStyle(.secondary)
            }
            #endif
            #if TTT2_ENGINE
            Section("Audio"){Slider(value:$volume,in:0...1).onChange(of:volume){_,v in TTT2SetVolume(Float(v))};Text("Volume \(Int(volume*100))%")}
            #else
            Section("Audio — pending engine"){Slider(value:$volume,in:0...1);Text("Volume \(Int(volume*100))%")}
            #endif
            Section("About"){Text("PortLibrary • v1.0.0 test build");Text("Requires your own compatible WUA. Device verification pending.")}
        }
    }
}
