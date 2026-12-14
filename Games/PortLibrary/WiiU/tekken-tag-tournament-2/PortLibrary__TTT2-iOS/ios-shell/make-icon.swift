import AppKit
let size = 1024
let context = CGContext(data:nil,width:size,height:size,bitsPerComponent:8,bytesPerRow:size*4,space:CGColorSpace(name:CGColorSpace.sRGB)!,bitmapInfo:CGImageAlphaInfo.noneSkipLast.rawValue)!
NSGraphicsContext.saveGraphicsState(); NSGraphicsContext.current=NSGraphicsContext(cgContext:context,flipped:false)
let r=CGRect(x:0,y:0,width:size,height:size)
do {
    NSGradient(starting:NSColor(srgbRed:0.055,green:0.07,blue:0.11,alpha:1),ending:NSColor(srgbRed:0.23,green:0.035,blue:0.065,alpha:1))!.draw(in:r,angle:35)
    func polygon(_ pts:[CGPoint],_ color:NSColor) {
        let p=NSBezierPath(); p.move(to:pts[0]); for pt in pts.dropFirst(){p.line(to:pt)};p.close();color.setFill();p.fill()
    }
    let red=NSColor(srgbRed:0.93,green:0.14,blue:0.23,alpha:1)
    polygon([CGPoint(x:0,y:0),CGPoint(x:0,y:214),CGPoint(x:1024,y:790),CGPoint(x:1024,y:590)],red.withAlphaComponent(0.18))
    polygon([CGPoint(x:0,y:70),CGPoint(x:0,y:99),CGPoint(x:1024,y:677),CGPoint(x:1024,y:648)],red)
    polygon([CGPoint(x:0,y:930),CGPoint(x:540,y:930),CGPoint(x:477,y:900),CGPoint(x:0,y:900)],red)
    func label(_ value:String,_ font:NSFont,_ color:NSColor,_ y:CGFloat){
        let a:[NSAttributedString.Key:Any]=[.font:font,.foregroundColor:color]; let s=(value as NSString).size(withAttributes:a)
        (value as NSString).draw(at:CGPoint(x:(1024-s.width)/2,y:y),withAttributes:a)
    }
    label("TTT",NSFont(name:"HelveticaNeue-CondensedBlack",size:300) ?? NSFont.boldSystemFont(ofSize:270),.white,470)
    label("2",NSFont(name:"HelveticaNeue-CondensedBlack",size:350) ?? NSFont.boldSystemFont(ofSize:320),red,175)
    label("PORTLIBRARY",NSFont.systemFont(ofSize:42,weight:.heavy),NSColor.white.withAlphaComponent(0.88),94)

}
NSGraphicsContext.restoreGraphicsState()
let bitmap=NSBitmapImageRep(cgImage:context.makeImage()!)
try bitmap.representation(using:.png,properties:[:])!.write(to:URL(fileURLWithPath:CommandLine.arguments[1]))
