import SwiftUI
import UIKit
import GameController
import Combine

enum VPAD {
    static let a: UInt32 = 0x8000, b: UInt32 = 0x4000, x: UInt32 = 0x2000, y: UInt32 = 0x1000
    static let left: UInt32 = 0x0800, right: UInt32 = 0x0400, up: UInt32 = 0x0200, down: UInt32 = 0x0100
    static let zl: UInt32 = 0x0080, zr: UInt32 = 0x0040, l: UInt32 = 0x0020, r: UInt32 = 0x0010
    static let plus: UInt32 = 0x0008, minus: UInt32 = 0x0004, ls: UInt32 = 0x40000, rs: UInt32 = 0x20000
}
struct PadState: Equatable {
    var bits: UInt32 = 0
    var lx: Float = 0, ly: Float = 0, rx: Float = 0, ry: Float = 0
}
@MainActor final class ControllerModel: ObservableObject {
    @Published private(set) var state = PadState()
    @Published private(set) var connected = false
    @Published private(set) var lastTouch = Date()
    var onState: ((PadState) -> Void)?
    private var touch = PadState()
    private var physical = PadState()
    private var timer: Timer?
    init() {
        timer = Timer.scheduledTimer(withTimeInterval: 1.0/60.0, repeats: true) { [weak self] _ in
            MainActor.assumeIsolated { self?.poll() }
        }
        poll()
    }
    func reveal() { lastTouch = Date() }
    func setTouch(_ next: PadState) {
        if next != touch { touch = next; reveal(); publish() }
    }
    func clearTouch() { touch = PadState(); publish() }
    func clear() { touch = PadState(); physical = PadState(); publish() }
    private func publish() {
        let next = PadState(bits: touch.bits | physical.bits,
            lx: abs(touch.lx) > 0.01 ? touch.lx : physical.lx,
            ly: abs(touch.ly) > 0.01 ? touch.ly : physical.ly,
            rx: abs(touch.rx) > 0.01 ? touch.rx : physical.rx,
            ry: abs(touch.ry) > 0.01 ? touch.ry : physical.ry)
        if state != next { state = next; onState?(next) }
    }
    private func poll() {
        let pad = GCController.controllers().first(where: { $0.extendedGamepad != nil })?.extendedGamepad
        let active = pad != nil
        if active != connected { connected = active; reveal() }
        guard let p = pad else { physical = PadState(); publish(); return }
        var b: UInt32 = 0
        // Physical positions, not printed letters: Xbox/PS bottom -> Wii U B.
        for (pressed, bit) in [(p.buttonA.isPressed, VPAD.b), (p.buttonB.isPressed, VPAD.a),
            (p.buttonX.isPressed, VPAD.y), (p.buttonY.isPressed, VPAD.x),
            (p.dpad.left.isPressed, VPAD.left), (p.dpad.right.isPressed, VPAD.right),
            (p.dpad.up.isPressed, VPAD.up), (p.dpad.down.isPressed, VPAD.down),
            (p.leftShoulder.isPressed, VPAD.l), (p.rightShoulder.isPressed, VPAD.r),
            (p.leftTrigger.isPressed, VPAD.zl), (p.rightTrigger.isPressed, VPAD.zr),
            (p.buttonMenu.isPressed, VPAD.plus), (p.buttonOptions?.isPressed ?? false, VPAD.minus),
            (p.leftThumbstickButton?.isPressed ?? false, VPAD.ls),
            (p.rightThumbstickButton?.isPressed ?? false, VPAD.rs)] {
            if pressed { b |= bit }
        }
        func dead(_ x: Float) -> Float { abs(x) < 0.12 ? 0 : x }
        physical = PadState(bits:b, lx:dead(p.leftThumbstick.xAxis.value), ly:dead(p.leftThumbstick.yAxis.value),
            rx:dead(p.rightThumbstick.xAxis.value), ry:dead(p.rightThumbstick.yAxis.value))
        publish()
    }
}
struct ControllerLayout {
    var scale: Double = 1, opacity: Double = 0.75, inset: Double = 0
    var hideSticks = false
}
@MainActor final class PadSurface: UIView {
    weak var model: ControllerModel?
    var config = ControllerLayout() { didSet { setNeedsDisplay() } }
    private struct Region {
        let label: String; let mask: UInt32; let rect: CGRect; let kind: Int
    }
    private var active: [ObjectIdentifier: (Region, CGPoint)] = [:]
    override init(frame: CGRect) {
        super.init(frame: frame)
        backgroundColor = .clear
        isMultipleTouchEnabled = true
        isOpaque = false
        accessibilityLabel = "Virtual Wii U gamepad"
    }
    required init?(coder: NSCoder) { fatalError("init(coder:) not supported") }
    private func regions() -> [Region] {
        let w = bounds.width, h = bounds.height
        let u = max(20, min(w/15.5, h/7.7) * config.scale)
        let inset = max(0, min(config.inset, 50))
        let lx = 2.0*u + inset, rx = w - 2.0*u - inset, y = h - 2.0*u
        func reg(_ label:String,_ bit:UInt32,_ x:CGFloat,_ y:CGFloat,_ width:CGFloat,_ height:CGFloat,_ kind:Int = 0) -> Region {
            Region(label: label, mask:bit, rect:CGRect(x:x-width/2,y:y-height/2,width:width,height:height),kind:kind)
        }
        var a = [
            reg("D-PAD",0,lx,y,3*u,3*u,1),
            reg("X",VPAD.x,rx,y-1.15*u,u,u), reg("A",VPAD.a,rx+1.15*u,y,u,u),
            reg("B",VPAD.b,rx,y+1.15*u,u,u), reg("Y",VPAD.y,rx-1.15*u,y,u,u),
            reg("L",VPAD.l,lx-0.75*u,u,1.25*u,0.7*u), reg("ZL",VPAD.zl,lx+0.75*u,u,1.25*u,0.7*u),
            reg("ZR",VPAD.zr,rx-0.75*u,u,1.25*u,0.7*u), reg("R",VPAD.r,rx+0.75*u,u,1.25*u,0.7*u),
            reg("−",VPAD.minus,w/2-0.7*u,h-0.65*u,u,0.62*u), reg("+",VPAD.plus,w/2+0.7*u,h-0.65*u,u,0.62*u)
        ]
        if !config.hideSticks {
            a += [reg("L",0,lx+2.25*u,y-0.55*u,1.8*u,1.8*u,2),
                reg("R",0,rx-2.25*u,y-0.55*u,1.8*u,1.8*u,3)]
        }
        return a
    }
    override func point(inside point: CGPoint, with event: UIEvent?) -> Bool { regions().contains { $0.rect.contains(point) } }
    override func draw(_ rect: CGRect) {
        for r in regions() {
            let pressed = active.values.contains { $0.0.label == r.label && $0.0.kind == r.kind && $0.0.mask == r.mask }
            let path = UIBezierPath(roundedRect:r.rect, cornerRadius:r.kind == 1 ? r.rect.width*0.27 : r.rect.height*0.48)
            UIColor.white.withAlphaComponent(pressed ? 0.38 : 0.12).setFill(); path.fill()
            UIColor.white.withAlphaComponent(0.46).setStroke(); path.lineWidth=1.2; path.stroke()
            let title = r.kind == 1 ? "✚" : r.label
            let size: CGFloat = r.kind == 1 ? r.rect.height*0.64 : min(r.rect.height*0.43,18)
            let attrs: [NSAttributedString.Key:Any] = [.font:UIFont.systemFont(ofSize:size,weight:.bold), .foregroundColor:UIColor.white]
            let s = (title as NSString).size(withAttributes:attrs)
            (title as NSString).draw(at:CGPoint(x:r.rect.midX-s.width/2,y:r.rect.midY-s.height/2),withAttributes:attrs)
            if r.kind >= 2 {
                let p = active.values.first(where: { $0.0.kind == r.kind })?.1 ?? CGPoint(x:r.rect.midX,y:r.rect.midY)
                let radius = r.rect.width*0.32
                let dx = max(-radius,min(radius,p.x-r.rect.midX))
                let dy = max(-radius,min(radius,p.y-r.rect.midY))
                UIColor.white.withAlphaComponent(0.27).setFill()
                UIBezierPath(ovalIn:CGRect(x:r.rect.midX+dx-radius/2,y:r.rect.midY+dy-radius/2,width:radius,height:radius)).fill()
            }
        }
    }
    private func recompute() {
        var s = PadState()
        for (r,p) in active.values {
            let x = Float((p.x-r.rect.midX)/(r.rect.width*0.4))
            let y = Float((r.rect.midY-p.y)/(r.rect.height*0.4))
            if r.kind == 1 {
                if x < -0.27 { s.bits |= VPAD.left }; if x > 0.27 { s.bits |= VPAD.right }
                if y < -0.27 { s.bits |= VPAD.down }; if y > 0.27 { s.bits |= VPAD.up }
            } else if r.kind >= 2 {
                let length = max(1,hypotf(x,y))
                if r.kind == 2 { s.lx=x/length; s.ly=y/length } else { s.rx=x/length; s.ry=y/length }
            } else { s.bits |= r.mask }
        }
        model?.setTouch(s); setNeedsDisplay()
    }
    override func touchesBegan(_ touches:Set<UITouch>,with event:UIEvent?) {
        for t in touches {
            let p=t.location(in:self)
            if let r=regions().first(where:{$0.rect.contains(p)}) { active[ObjectIdentifier(t)]=(r,p) }
        }
        model?.reveal(); recompute()
    }
    override func touchesMoved(_ touches:Set<UITouch>,with event:UIEvent?) {
        for t in touches { let id=ObjectIdentifier(t); if let (r,_)=active[id] { active[id]=(r,t.location(in:self)) } }
        recompute()
    }
    override func touchesEnded(_ touches:Set<UITouch>,with event:UIEvent?) {
        for t in touches { active.removeValue(forKey:ObjectIdentifier(t)) }; recompute()
    }
    override func touchesCancelled(_ touches:Set<UITouch>,with event:UIEvent?) { touchesEnded(touches,with:event) }
    func reset() { active.removeAll(); recompute() }
}
struct VirtualPad: UIViewRepresentable {
    let model: ControllerModel
    let config: ControllerLayout
    func makeUIView(context:Context)->PadSurface { let v=PadSurface(); v.model=model; v.config=config; return v }
    func updateUIView(_ view:PadSurface, context:Context) { view.config=config; view.alpha=config.opacity }
    static func dismantleUIView(_ uiView:PadSurface, coordinator:()) { uiView.reset() }
}
