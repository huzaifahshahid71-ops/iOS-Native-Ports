import Foundation

enum DiscFormat: String, Sendable { case wua, wud, wux }
struct DiscCandidate: Sendable {
    let format: DiscFormat
    let bytes: UInt64
    let note: String
}
enum DiscProbeError: LocalizedError {
    case invalid(String)
    var errorDescription: String? { switch self { case .invalid(let message): return message } }
}
enum DiscProbe {
    private static func number(_ data: Data, _ off: Int, _ count: Int, little: Bool) -> UInt64 {
        (0..<count).reduce(UInt64(0)) { acc, i in
            (acc << 8) | UInt64(data[off + (little ? count - 1 - i : i)])
        }
    }
    static func inspect(_ url: URL) throws -> DiscCandidate {
        guard ["wua", "iso", "wud", "wux"].contains(url.pathExtension.lowercased()) else { throw DiscProbeError.invalid("Select a WUA, ISO, WUD or WUX file.") }
        let handle = try FileHandle(forReadingFrom: url)
        defer { try? handle.close() }
        let length = try handle.seekToEnd()
        func read(_ offset: UInt64, _ size: Int) throws -> Data {
            guard offset <= length, UInt64(size) <= length - offset else { throw DiscProbeError.invalid("Truncated image.") }
            try handle.seek(toOffset: offset)
            let data = try handle.read(upToCount: size) ?? Data()
            guard data.count == size else { throw DiscProbeError.invalid("Incomplete read.") }
            return data
        }
        guard length >= 32 else { throw DiscProbeError.invalid("File is too small.") }
        let head = try read(0, 32)
        if head.prefix(4) == Data("WUX0".utf8) {
            guard number(head, 4, 4, little: true) == 0x1099d02e else { throw DiscProbeError.invalid("Invalid WUX signature.") }
            let sector = number(head, 8, 4, little: true)
            let raw = number(head, 16, 8, little: true)
            guard sector == 0x8000, raw > 0, raw <= 64 * 1024 * 1024 * 1024, raw % sector == 0 else { throw DiscProbeError.invalid("Unsupported WUX geometry.") }
            let entries = raw / sector
            let indexEnd = 32 + entries * 4
            let payloadStart = ((indexEnd + sector - 1) / sector) * sector
            guard payloadStart < length, (length - payloadStart) % sector == 0 else { throw DiscProbeError.invalid("Invalid WUX bounds.") }
            let stored = (length - payloadStart) / sector
            var done: UInt64 = 0
            while done < entries {
                let count = Int(min(entries - done, 16384))
                let table = try read(32 + done * 4, count * 4)
                for i in 0..<count {
                    guard number(table, i * 4, 4, little: true) < stored else { throw DiscProbeError.invalid("WUX sector index outside file.") }
                }
                done += UInt64(count)
            }
            return DiscCandidate(format: .wux, bytes: length, note: "WUX structure recognized. Filesystem and game revision not verified.")
        }
        if length >= 144 {
            let footer = try read(length - 144, 144)
            if number(footer, 140, 4, little: false) == 0x169f52d6 {
                guard number(footer, 136, 4, little: false) == 0x61bf3a01, number(footer, 128, 8, little: false) == length else { throw DiscProbeError.invalid("Damaged or unsupported ZArchive footer.") }
                return DiscCandidate(format: .wua, bytes: length, note: "ZArchive recognized. Filesystem and revision not verified.")
            }
        }
        if head.prefix(6) == Data("WUP-P-".utf8), length >= 0x10000, length % 0x8000 == 0 {
            let product = String(decoding: head.prefix(16), as: UTF8.self).split(separator:"\0").first.map(String.init) ?? ""
            return DiscCandidate(format: .wud, bytes: length, note: "Wii U disc header: \(product). Game revision and filesystem not verified.")
        }
        throw DiscProbeError.invalid("Not a recognized Wii U image. Renaming an unrelated ISO does not convert it.")
    }
}
