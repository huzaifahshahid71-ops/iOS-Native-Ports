// Records the Mac's system audio (every app, so the iOS Simulator's too) to a 48 kHz stereo 16-bit WAV through
// ScreenCaptureKit. Needs the Screen Recording permission of the app that runs it (System Settings > Privacy &
// Security > Screen & System Audio Recording); macOS asks the first time. No downloads: swiftc ships with Xcode.
//   swiftc -O capture_audio.swift -o capture_audio && ./capture_audio OUT.wav SECONDS
import Foundation
import ScreenCaptureKit
import CoreMedia
import AVFoundation

final class Rec: NSObject, SCStreamOutput, SCStreamDelegate {
    var pcm = Data()
    func stream(_ s: SCStream, didOutputSampleBuffer sb: CMSampleBuffer, of type: SCStreamOutputType) {
        guard type == .audio, sb.isValid else { return }
        try? sb.withAudioBufferList { abl, _ in
            guard let fmt = sb.formatDescription?.audioStreamBasicDescription else { return }
            let n = Int(sb.numSamples)
            let chans = Int(fmt.mChannelsPerFrame)
            let bufs = abl.unsafeMutablePointer.pointee
            let list = UnsafeMutableAudioBufferListPointer(abl.unsafeMutablePointer)
            _ = bufs
            var out = [Int16](repeating: 0, count: n * 2)
            for c in 0..<2 {
                let src = list[min(c, list.count - 1)]
                guard let p = src.mData?.assumingMemoryBound(to: Float.self) else { continue }
                let planar = list.count >= chans && chans > 1
                for i in 0..<n {
                    let v = planar ? p[i] : p[i * max(chans, 1) + min(c, chans - 1)]
                    out[i * 2 + c] = Int16(max(-1, min(1, v)) * 32767)
                }
            }
            out.withUnsafeBytes { pcm.append(contentsOf: $0) }
        }
    }
    func stream(_ s: SCStream, didStopWithError e: Error) { fputs("stream stopped: \(e)\n", stderr) }
}

func writeWav(_ path: String, _ pcm: Data) {
    var h = Data()
    func u32(_ v: UInt32) { var x = v.littleEndian; h.append(Data(bytes: &x, count: 4)) }
    func u16(_ v: UInt16) { var x = v.littleEndian; h.append(Data(bytes: &x, count: 2)) }
    h.append("RIFF".data(using: .ascii)!); u32(UInt32(36 + pcm.count)); h.append("WAVEfmt ".data(using: .ascii)!)
    u32(16); u16(1); u16(2); u32(48000); u32(48000 * 4); u16(4); u16(16)
    h.append("data".data(using: .ascii)!); u32(UInt32(pcm.count))
    try? (h + pcm).write(to: URL(fileURLWithPath: path))
}

let a = CommandLine.arguments
guard a.count >= 3, let secs = Double(a[2]) else { fputs("usage: capture_audio OUT.wav SECONDS\n", stderr); exit(2) }
let rec = Rec()
Task {
    do {
        let content = try await SCShareableContent.excludingDesktopWindows(false, onScreenWindowsOnly: false)
        guard let d = content.displays.first else { fputs("no display\n", stderr); exit(3) }
        let cfg = SCStreamConfiguration()
        cfg.capturesAudio = true
        cfg.sampleRate = 48000
        cfg.channelCount = 2
        cfg.excludesCurrentProcessAudio = true
        cfg.width = 2; cfg.height = 2
        let st = SCStream(filter: SCContentFilter(display: d, excludingWindows: []), configuration: cfg, delegate: rec)
        try st.addStreamOutput(rec, type: .audio, sampleHandlerQueue: DispatchQueue(label: "audio"))
        try await st.startCapture()
        print("capturing \(secs) s"); fflush(stdout)
        try await Task.sleep(nanoseconds: UInt64(secs * 1e9))
        try await st.stopCapture()
        writeWav(a[1], rec.pcm)
        print("wrote \(a[1]): \(rec.pcm.count / 4) frames")
        exit(0)
    } catch {
        fputs("capture failed: \(error)\n", stderr)
        exit(4)
    }
}
RunLoop.main.run()
