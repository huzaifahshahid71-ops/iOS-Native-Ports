#if TTT2_ENGINE
import SwiftUI
import UIKit
import QuartzCore
import Metal
struct MetalGameView: UIViewRepresentable {
    let ready: () -> Void
    func makeUIView(context: Context) -> GameSurface { let view = GameSurface(); view.ready=ready; return view }
    func updateUIView(_ view: GameSurface, context: Context) { }
}
final class GameSurface: UIView {
    override class var layerClass: AnyClass { CAMetalLayer.self }
    var ready: (() -> Void)?
    private var didStart=false
    override func layoutSubviews() {
        super.layoutSubviews(); guard let metal = layer as? CAMetalLayer, bounds.width>0, bounds.height>0 else{return}
        if !didStart {metal.device=MTLCreateSystemDefaultDevice();metal.pixelFormat = .bgra8Unorm}
        let scale=window?.screen.scale ?? 1
        metal.drawableSize=CGSize(width:bounds.width*scale,height:bounds.height*scale)
        TTT2SetMetalLayer(Unmanaged.passUnretained(metal).toOpaque(),UInt32(metal.drawableSize.width),UInt32(metal.drawableSize.height),60)
        if !didStart {didStart=true;DispatchQueue.main.async{self.ready?()}}
    }
}
#endif
