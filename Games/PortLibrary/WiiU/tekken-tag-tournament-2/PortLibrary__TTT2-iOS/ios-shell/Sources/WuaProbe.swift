import Foundation
enum WuaProbe {
    static func inspect(_ url: URL) -> String {
        var result = [CChar](repeating:0,count:512)
        let code=url.path.withCString { path in
            result.withUnsafeMutableBufferPointer { ptr in
                TTT2ValidateWua(path,ptr.baseAddress,ptr.count)
            }
        }
        return (code == 0 ? "Validated: " : "Not compatible: ") + String(cString:result)
    }
}
