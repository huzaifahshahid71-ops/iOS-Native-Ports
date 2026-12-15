#!/usr/bin/env python3
"""Fails when shader code taken from the remake comes back into the tree.

Paper Cut's remake look reads the player's own copy of the remake on their device. Nothing written from the
shaders in the remake's files is kept in the repository or the builds. This check is run by ctest (remake_shader_lint) and can
be run by hand:

    python tools/port/remake_shader_lint.py [repo root]

It fails on:
  1. shader source (WGSL entry points or bindings) in any remake_* source file, and on any shader file under a
     remake folder;
  2. notes in the style of a shader listing: constant-buffer slots written as Env[N], View[N], Material[N],
     Shape[N] or Emitter[N], compiler temporaries (temp_N), immediates (c0.N), .glsl files (notes on a shader
     taken apart: tools/port/remake_source_lint.py);
  3. tokens of the removed passes, the removed room reverb and the removed remake road camera (and, in the
     listed here only as SHA-256 hashes (so the list repeats nothing). The camera's number-literal rule is retired:
     the camera rewrite takes its exact numbers from a clean-room behaviour description, and bare numbers are facts;
  4. a generated shader cache committed to the tree (remake_shaders*.cache, *.remake.wgsl);
  5. tokens and numbers of the removed sub-params light code (its timings and names written from the remake's
     scripts, now read from the player's files at run time: port/include/port/remake_subparams.h), as hashes too:
     its identifiers anywhere, its numbers in the light's own files and the rooms' scripts (rels/);
  6. tokens of the removed remake light code (its set reader, lamps and tone, 11-26: now our own room_set.cpp and
     room_lamps.cpp), as hashes too, anywhere;
  7. tokens of the removed remake effect code (remake_fx.cpp's per-slot alpha source and its default shader's lights,
     11-26: rewritten from our own census and behaviour spec), as hashes too, anywhere.
"""
import hashlib
import os
import re
import subprocess
import sys

SRC_EXT = (".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".wgsl", ".py", ".cmake", ".txt", ".json", ".toml", ".md")
# (paths the check reads; docs and tests too, but not this file)
ROOTS = ("port", "src", "rels", "tools", "tests", "docs", "include", "cmake", "CMakeLists.txt")
SELF = "tools/port/remake_shader_lint.py"

WGSL = re.compile(r"@(fragment|vertex|compute)\b|@group\(\d+\)\s*@binding|var<uniform>|textureSample(Level)?\(")
NOTES = [
    (re.compile(r"\b(Env|View|Material|Shape|Emitter)\[\d+\]"), "a shader constant-buffer slot"),
    (re.compile(r"\btemp_\d{2,}\b"), "a shader compiler's temporary"),
    (re.compile(r"\bc0\.\d{2,4}\b"), "a shader listing's number"),
    (re.compile(r"\.glsl\b"), "a GLSL file"),
]
# sha256(token)[:16] of identifiers that only the removed passes had (shader names, their passes' own words)
TOKEN_HASHES = {'be6bdc5e80be89fd', 'c4564c8490d585ec', '85b613bf2f222e04', 'ea07ea3c2b9b6266', '1224a2015162914f', '3982c82c78794b3f', '973dd5313a611698', '445511a239f6563e', '67bc835798f52444', 'c88dfb8d88e31dea', '66b78381bd0a2ad4', 'cb0f0bb7063535f9', 'b4db640941351b11', '8d2bfdfac580bc1c', '88ac62292ee0652f', 'dabfa3b83d86297b', 'c28a6260a166b00d', '949679c8cae2f05f', 'd391f1c38da31c9a', 'edc4eee97b05ffe9', '48f6c4f6efc21dc9', 'b66233980bff06b3', '593e10e326a60ae4', '2c51bd650f5a369e', 'd2be4a703cb7e9a0', 'a84bab43022d2e14', 'd9da38ff9815c80e', '1e9f9e20a1c55143', '8ffd3f688c9063c5', '0dd04e817d1af89d', 'efcf36b3d0cdb87a', '6a545e9bda27c699', '46a4aba15df36610', '8aa317b9ca4f5137', '46e725243335ba23', '3af9bf81732344dc', '1e5364d2ebbc57ff', 'd50a5c4a5429008b', 'd8fde189feb5a61c', 'c389f3583353bcd9', '5473e14c822146fb', 'b611a17a934eefae', 'dd7bf62aae4a160d', '45e696e8f2293a1f', 'e2592aae7a9bc07c', '40b25bd93e079c01', 'f1771eb6ae50af5b', '1d7dd43a002748c2', '29f138cfcfa06b41', '585bab5238a912ac', '46c16e52b689c30d', 'b97fe5fa1b25cfec', '62fae701f60d2a86', '0ff7d6ef7ff2f8be', 'f3ca8004ef2f32bd', '0a53985f5508c4a5', '70a99c325a764c9a', '13e3fd6726b88fa8', 'c169f13be7e650b7', 'd5d7554e094e5700', '0c2ea628ac030087', 'fb2f1e81890b7a7d', 'd894681eacdfaba7', '2e539bf3a021d22d', '9bde2b5e0986026c'}
# sha256(token)[:16] of identifiers only the removed room-reverb code had (remake_reverb_pc.c and the old
# preset/send readers in remake_sound_tables_pc.c, 11-26); the reverb now is our own Freeverb
REVERB_TOKEN_HASHES = {'82827f49ca1d39d7', 'a429427158bcc254', '2f0f5b9db99baeeb', 'e95444a63773756d', '4307d23ffc9f5b8a', '58609c2fcc99451b', '094bb0c0a4fab230', '2d7766292f340672', '51b57cfb34d0da0c', '9e0a5344f98bc354', 'b97e4b9e309c63b4', '5328a46b0fee3357', '9ca503a7cdceae58', 'd9a86055868db67e', '28c54500676b344c', '9928c80fb74c9013', '4edeb51050accd24', '9fbe497169fc63e5', '5cd8d483b331628c', 'afb51b7039c8f4e8', '4bd9ef87fb81127b', 'ed858aefcd71d582', '1d108d3f14cb2547', 'c6eb85fd5232e1f9', 'aee3f27c1ec3f421', '640fe87ea4e5d971', '822fb392a3d37283', '56aae407c2d40fdd', 'b36e8179b805da0f', '1abb4b680c43346f', '13eab9a0fd49a932', 'f0e391cdb73b54f7', 'c9d06c5ddc1822bb', 'db886b97e07eb484', '2780c59b10c225e4', '21df1b4f561aabd7', '29605e195d3d8ce5', '45a1f8856ddf7fc2', 'f8d4ccd9de9cd479', '895bc74430a63571', '59ddc9e0e9187771', '1cff8d48a7b98e42', 'b96d4a8c26eb79d5', '23b75ef3f86d97c5', '46f28d3f562385a9', 'ec9ddddde7e5e7e5', 'd023cbdc237c43b9', '21db22317b0a1062', '699f321ecd5f2a2f', '240a51db985a3e21', '247c0d6bd0e6da9c', '53727c90c2afee57', 'c98163e8f359df6d', '52aefb37aa0404d1', 'cf8b6263fa89ca14', '2ae808ac2d456f67', 'beec55d9618d0cd2', '9652f5fc68baa104', '0c4c6a4ed5e84188', 'a8cb03b29582385a', 'de763487a8fb5d95', '852893dc17d5ccd0', '878756a39a613203', 'c9f1df183d528943', '19148028fafa7207', '1ac006d6184b2c9c', '43941b3edeef48c8', '388652d8b337e65e', '8526d1726badb236', '8b12c6d1f6f9006a', '9ebb5ad4a21c77bb', '30af1debdb28fc58', '01673fdb5ec7c959', 'f3ec2a7dcfd40269', '4e0facf766f160b6', '489d5f4be9e6c17a', 'cb2e93810ad67819', '8343c6b145376fb6', '3992ad22cc8902c4', '414e145d0a1cf2a0', 'ed0efe6c1f167ddc', '461fa4a68893c4b7', '6c8aadbf08318e00', 'a76e0b053d3774b8', '511c5924ffd7d1ce', '8597e42800564a27', 'e0aa4b84b3955f7b'}
# sha256(token)[:16] of identifiers and numbers only the removed sub-params light code had
SUBP_TOKEN_HASHES = {'79f23ec35489b64a', 'c7c019b37d840bad', '6d79a7f292ce43d5', 'd096f12e0685d036', '0df895bd2c9fb060', '8b69beb8ad6a73bc', '65152c91b6e25c21', '6ed728299eb4a208', 'eec286e9172ecbd6', 'dce1880e4a6a888b', '08ecae766b2f7797', '35187dbbb84ef016', 'd3145de4a7fe9a90', '8b8d88f19ff6e95f', '480cc346d5b29293', '82274835b6d1dc4f', '51b0a35d112befb6', '0d86800d397d73e6', '4e18f63cd0c01a47', 'c9457771c4805bbf', '87b4221fda6ce9c6', '716fd37d1cf11976', '768536ed9b408fef', 'ecc27c16a6334842', 'fd87f91759bde4db', '371987259c05f9cc', '81e91fb4d7e1e666', 'd9e258d9f52ec2df', 'f05e1ba030be4fde', '4aa3e6ad44b95fbf', '7c7dcb1f215c08b9', '28ac665ba6eed1e0', 'c2bb9e9750c47f2b', '28e323704128e4c6', 'e101c0f80592deff', 'e7404f384c55230c', 'a11c2aac2b6f6742', 'f64c973f24107ebd', '70d231afc0888582', '20d8093206f226b1', '86c515a21e2e9f5c', '1c9d8796c710a84d'}
SUBP_NUMBER_HASHES = {'15adc3e7e1c10c9c', 'caac67952f8cd5c1', '452d08305fd1e6dc', '11036499ec1d7e08', '9e0b4cf4674e99f3'}
SUBP_NUM = re.compile(r"(?<![\w.])\d+\.\d+(?=f?(?![\w.]))|(?<![\w.])\d{3,}(?![\w.])")
SUBP_NUM_FILES = re.compile(r"(^rels/.*\.c$)|remake_sub|sublight")
# the same for the removed remake road camera (its own identifiers, any tracked file). Its number-literal rule is
# retired: the camera rewrite takes its exact numbers from a clean-room behaviour description
CAM_TOKEN_HASHES = {'01d184018bfca008', '01e62499699b5b28', '0359ffcfd5da5246', '08e0ee78a38db85a', '08f21175e15b8ce5', '0a55cdc5cfb4daec', '0ac9aec23e660565', '13e5d02c022431e2', '1872066f91ad07b1', '1956a7ffeb9938c1', '1c33f1288fc1a6a0', '2651bcbc4c4b6aae', '32ca5dfa1f576f10', '32f8671d8ed72467', '358d3c88afce89f4', '37c51a75edeb3de2', '3b6dd06b1f073674', '3c3ffb1b156608f5', '4038daf1fb9ca458', '41272c9205ab0f13', '486f34ab0f54b9c5', '4b1ac1638b2bca6d', '4dc267949ef56709', '4fc0ced8b63893ba', '50dce7571aa919cb', '5737287fa78b2198', '5cd1697d31ffc7b3', '5cf63de92f7c54bd', '619ec11e0d4e90f5', '62689ca8287c0101', '6618370121237e55', '691e817f20f3fe41', '6f7104a3dbcb45f5', '7041cd641b47e108', '74ff1e2a54205447', '76a03ad7a7194c91', '78852013e3fd2a04', '7ec7adbe5700abde', '80f0a6ce01d69e30', '86d33ab4393ec3e9', '8d13f27ba1696b37', '8f1393405c7e2909', '912c9aad0e0f0bdd', '93cf7d6ad188277f', '983db76807d92fe8', '9f2446da1ca0893b', 'a0007c0fb2f8e189', 'a06fb90723d9e487', 'a42058c530451e52', 'a4e98b09ed130848', 'a70e54d8f6b1fd88', 'a731fa128f644dce', 'a81920b8e5fcca7e', 'a8a2145f0ac5b011', 'aa0abadf1ef5339d', 'aa7f70dae3d0157d', 'aa86abd423bded1d', 'ab8c9a4a2617a03c', 'abb51bc1dd247031', 'ad7b1a89e5b1a204', 'af83fe7e87230760', 'b15899bf5abbf844', 'b4d3c0f2096debbc', 'baafd2035c527737', 'bbaeb6b00d84f1cd', 'bc70d09416bbe805', 'bedb894bfa2a47cf', 'bf858d2ee1348d39', 'c1ce35e521f839a9', 'c825fdd26c43abc0', 'd06a70e743dbc0cf', 'd12ea406e200423e', 'd3de705eef333080', 'd762e61a656ff32d', 'e21cdcedf38d63f6', 'ee86208855568bd6', 'eee9f8cecdf8bc95', 'ef8e253ab90d786e', 'f7b2532c36fc1d8c', 'f84bed0fe27cd776', 'fd79910ac4c4895a'}
# sha256(token)[:16] of identifiers only the removed remake light code had (remake_light.cpp/.h, its key table and
# generator, and the lamp tool written from it)
LIGHT_TOKEN_HASHES = {'00bae6198e3f2b66', '014b597e73738237', '02090c5e353a3b75', '036a863e54884e25', '036cb73b4ab292d9', '03849239dae1693e', '0419df968b31611b', '056128a284f1fb16', '0580b7291164d93b', '06c822af95485a72', '06d3707a2ab5c4cc', '07acf314fa26e1c3', '08463c3aa60e1984', '084f0f7df49094ce', '08b882976eb4c774', '09c7fc763a8a3116', '0a5373476aac2da3', '0ab8f4b5d01f5a28', '0b6cbf2fedc5d0cd', '0c4c561136f6ba42', '0d14c8ca950942f8', '0d19f1806b0ddf4f', '0dad0f77289c1450', '0e049740496dd744', '0e085a3a3dd42cad', '0e437dc5f6f28617', '0e6e5fc9c8ed93ed', '0f04d3dcd8eb76c7', '0f7fccbcc329b242', '0fd8ef4104345af6', '10065e1b948a4b06', '121d05b88e9b0524', '131b119242fa2412', '1511af7eab441a49', '15fd01662377cc1a', '160c37a8bb1e641a', '16cdb4760e572982', '17dd1ce733fc1036', '1878ba85a4852fe5', '18b752331722be4e', '190699635de9bb11', '194aacb010aceb2a', '196b599a159d40b6', '197580558693a4ab', '19ddf384ce5cc20e', '1a4db3991080e129', '1a7ab2afb86ae1c3', '1ae3f3a79e685b27', '1b94a4267014f79b', '1c3c1c3906ebe873', '1c60a955beeeaf8c', '1d5e3791fabc2cc1', '1e06671240ec2732', '1e59c6c863827afe', '1e5c331c19a91348', '1ec2ba1cb31281db', '1f410f2097daba4d', '1fd6060e7247c434', '1fe2b52c4623b18d', '204da31ffbf71ed6', '205876e27b0f4a20', '20bb6620a6d26530', '214de08abc82c935', '217d5bcd72c2a533', '217fd85d9b191867', '2185d8f49d4a4d03', '2402f98092638ea7', '2605af18b10a5bdd', '26ae86833afbf57d', '26cefca812e490e6', '271b78392e53eff9', '2821554cc20ca9dd', '2865ed49088b3732', '2980e4a800578cb4', '29aabccb76163847', '2a6e914f58e1f53d', '2a8bdbf87c53de24', '2b52f28766a3e15c', '2c3828e2db931ab1', '2cd218e640908cc5', '2e0c42c11571951e', '2e7f031a8009c732', '2e8f23043bb2fb9e', '2efbc4f86e15117f', '2efc39ef5ac106f8', '2f47164e21b1aed5', '3023939b7ef0d23e', '309bbb097d9dc7a3', '30d72da0bc3eb15b', '312ffeaeb5eeaaf9', '326dfe0e5db51bdc', '327f20fcd8fac46f', '3311fd56f6a6fabc', '3314e52b81831f31', '334da8901de0720c', '338547338bc6633f', '3457fa8b11079f91', '36883a3cc77f094d', '36ac2d473360343e', '36aefefbdae76692', '36e61f8bab107da2', '3717170319944e97', '37f5fe874bcb4389', '38a2e840bccbdb5c', '398b924727431c04', '3a12b051e0416dc3', '3a1c6eff175045c4', '3aaec59ee1535a4f', '3ad563d9932fbf96', '3aea9df6c39a2e09', '3b25ad27060661a6', '3b6b10e6ce233a59', '3bd0d5ca46b98235', '3c78495cef33b74e', '3d15b7193386c693', '3d2360da526f56b7', '3d9fc1ee4d69503f', '3ebc9cd72b13d031', '3f3c1f3735f26862', '42cdffc681e6b040', '4322d7e4c9626a69', '4337d296358a4127', '4392dd314093c352', '446a87b638c83da0', '45143944eb897d5e', '454e96d376909107', '46f56c97c8c9672c', '476edbf8f0236716', '4888d72eee8edb7a', '48d3bd1f7bea642b', '492a968efb474b90', '4942c622dd102606', '4a51a791d03eaf25', '4a889062ab57c32c', '4b7157bbf3127c5c', '4bddf36dac04874c', '4c43b04ce027d238', '4c70d3d527891856', '4ddda4c4575280e3', '4df2e07d3f10d247', '4e05c124e6bc8757', '4e1947ccd1085e35', '4ea5b6b66e390949', '4f00978ddecdc25d', '4f2ba8d6d1cdb934', '4f620db2d5168cd2', '4fe49b6aa2f11e06', '4feceee87bf948bc', '4feff161701385a0', '502837e2691b248f', '51489e61c1fce7a9', '51fbd013d2fcde98', '5205b162882a8646', '5254aa7108fe552e', '525db1031fbc4b63', '5450b724fbb197a1', '548fe78666d00502', '549cc5d96a2c5104', '55ae54e783b8d418', '5675cdad36a2e117', '575bef711cba72cc', '5767563c6e29a8a3', '577fab8e0d572273', '57f555a494090418', '58034f0e658a2038', '583a64c0dfe7f23c', '5988a759376d8da8', '59cd64c6e94ac4ed', '5a7aaee25233aecf', '5a9517ccd07e6c37', '5b5daee2be89386d', '5be3be7dabd9d7cd', '5bef9954ac8f6895', '5c589613c2ea1c49', '5cbbbfc64a51c6c4', '5e199a3b2bbdcb42', '5e443d5faad04f1a', '5f0a874ac88622df', '5f22cf70a96d3370', '5f4d094e3c57bb48', '5ff2fa96d44ab895', '5ff3ecd11e2f263c', '61295bdb0dcacc94', '6145d42e893ecd35', '61734b9479041e5e', '64f66dbddd6e0c76', '65a9f445fee7f137', '65d16b56b873f7ae', '661b184b429a779b', '66278d9b03794dd7', '662817cc7a1a3533', '666494bd6e3d1ff8', '6680b22b608d6ec1', '668457c29f6b152a', '6699c66cb1588a5c', '6727d62a640a7399', '6768a040075aa5b2', '685bb544c76ef8ad', '69b5713b604680cc', '69bfb08ef08c0291', '69e158a2c3f34660', '6ab32541ec711f71', '6ac29fd627ba31bf', '6c03105728823a5b', '6c8e35ffb1004d33', '6ca862cd17cda90b', '6caa6cf04614e42c', '6dd5b707098ed9bd', '6e0e792639a39de7', '6f53b24e3b13f2d5', '6f738f4cfdc1c167', '6f8e39a629b948e6', '6fa6792ae01defc1', '70bf0648c080e36e', '7121a03ff57baaf8', '713ae8a29a8c69cf', '71c81e0eccbbb992', '71d19efdab1887f5', '72341844fda37a01', '72c4cc302a5366be', '733422a2b5874ca4', '7387cffb7cfb4233', '739980109e75f196', '76529dec59c1a784', '7696e9565eec355d', '76ab4d5ddb9b5d46', '78129ae9258ef546', '78c07be119bd1285', '78c4ea176b4ae92a', '78d55a693e1b5f2f', '7928589674170f7b', '796ca7acd4b66666', '799031b48a42bbd7', '79bfab1654ba7d0e', '7ae715ca5326f658', '7b17bf40fbe6abdd', '7b3225a0b32fd0ff', '7b7a5aa3f9d07087', '7bd328ba7b0ae437', '7c8673eb94498747', '7e5637acbcf42ca7', '7e73352846bb2142', '810ef1ddecc6c3cc', '82a7816424cccbe7', '82d357827646444e', '8362daebdeb0f076', '83cc084e2f2b3ade', '84041067bc18a096', '84159a15f0647490', '852663610c8b5a76', '85606c7f50c3d5f8', '85e2a7fc317386f7', '86d8c15aaa59da73', '8712fed62f04f95a', '871c306342026bfe', '88106434fe8542a9', '88340a4e439dd4d4', '885be544dfc38955', '8a226fee6cb557fb', '8b616656c3da157d', '8bb803dd7e16cfa6', '8beee34c3fe13b66', '8cbfd0e24794d9e9', '8d2062297100fb9c', '8d5b97b9650371cc', '8da6f31b11ca24b5', '915701bd1db2ffc8', '91b1a03e49583cea', '920bf09f38e01a3b', '9249a3092e3b38c1', '9407ac0ff17a2dee', '9429cc2c53725c2b', '961ff19bbb755d90', '97c861ddce95d85c', '982d52d73628fefa', '9850e21bdc5be485', '992fccf09b395a8f', '99de77a5da3a57eb', '9b18de2b274edbb5', '9d1dcd9025b109d1', '9f6caf27d884d5c7', '9f9bd80cdcb854e6', 'a021783a7d003950', 'a053b3f3b8a1057f', 'a0d9b97a453f6b57', 'a111eb4b59d2f14a', 'a13a7f9bd7c16a74', 'a1457cc9a61d126a', 'a15a77ecf79ae27c', 'a1c0f87567940787', 'a2d80919ef91888b', 'a3ac642307e78714', 'a44840a1c0c21e75', 'a54b6f9d63277d52', 'a559a3ecb53709bd', 'a5973d50bba50f7d', 'a5c343d5b989fd0a', 'a6a38da334905a12', 'a763e986ae4eda88', 'a84f09537b70aaa9', 'a87021cbcb171699', 'a89604ce57440711', 'a9572a6952cdb78b', 'aa0dea8bbaa4ce7c', 'ad835ccf9c919ad6', 'ad9631837706595b', 'ae4e0615635f01af', 'aec59c3403e7ae75', 'af84a77c5289c84a', 'afabcaa79e3db61d', 'afba723a9a9957c6', 'afe796ab205d4cfd', 'b04cd89f3da8b077', 'b0bbbb9117fd0d91', 'b243935d1a55cac9', 'b50d787c14305e54', 'b5df603e20b31898', 'b658250e231152d6', 'b6fde1cf5756b767', 'b7d0d0c73e72e8e1', 'b8154695e1612c5e', 'b84a1e799dc6d53f', 'b86667196e541907', 'b9db5f1cb5bb085b', 'bb48101ee3b9bc00', 'bbbecc3e7beeacd2', 'bc19c530032e469f', 'bc214bfcc2ca04d4', 'bcdb28680ef3b1bf', 'bcef114e52ee5f36', 'bcfe3cac11ca23ac', 'bd62b4eb6e0f33f0', 'bdc3c0b19571a0cf', 'bfa6ebd79a987418', 'bfae02b74621b616', 'bfd3b4b7409c88dc', 'c00dacfa1e22cdf6', 'c0e406fd5ae7a6b2', 'c126cb87080fb12c', 'c1560ae3cc3b59de', 'c1f412e2ad1a6456', 'c20041dd0e76447a', 'c271b5db642328db', 'c289555b1043eb5b', 'c32dc8b1281d0436', 'c3d2a91d1d26cd7a', 'c4b9dad84b830097', 'c4c3daa1cb132257', 'c4e4d6addbe4f675', 'c57c344e1c12341e', 'c5a7dcd812ba1a66', 'c652984558be79e0', 'c67542d13ad1524a', 'c6fdfdb6f61528e6', 'c82fb28d83a6ce43', 'c931a40ae52736c7', 'c9948a0012a44079', 'ca624a6649334ee2', 'caa5bf89053f562e', 'caecaa00115e435b', 'cb4451371c68093d', 'cc626fc9551e40c2', 'cee1e6a7b2025ac8', 'cf828187fe2c2b36', 'd00cd1fb60ef838c', 'd0495e3513eebf2a', 'd0520bbe53d51ee8', 'd1a5ee67a2df3a91', 'd1ad1cd06958879c', 'd1cb6dd2163afa8d', 'd1fc9f1da4b5adfc', 'd205802bf3a3a39e', 'd224fd47913b31ac', 'd2b0f5b91b78fd7c', 'd309f66b49da3554', 'd3980b452e1c31e4', 'd3f6b90e5e1141c0', 'd42fb552c7ff8e93', 'd556d6998cdf1e36', 'd58edcb77a7130bf', 'd5fe54dd9528c959', 'd64d9930cc3a83aa', 'd6733f398549dc40', 'd7c6a1973f757367', 'd8ef89c2ffec44d2', 'da08d509d4398d7f', 'da99f6fd1854da11', 'dac37a4df68b1222', 'dbaad115fa6af6e5', 'dc951a795cfb5ffc', 'dcb234fdf5b557d9', 'de23cf8ed1629464', 'de73f995c0298625', 'e0733f9a1abedc09', 'e0a261c21c1fb034', 'e0c52a7c35a4fb9c', 'e0fbb8db23f751b9', 'e13eb728d6a5eb52', 'e2a0d954cbea2b38', 'e2c400d933c93779', 'e37c228e1b0e71e9', 'e41f15060eb8e2ea', 'e4218a180fff7906', 'e476670328d325b1', 'e4b0dc681ad0683e', 'e55fe1078dbfd2c3', 'e61629b2e07fbb29', 'e632ab0f6f7a98a8', 'e66aeca8f48d7907', 'e756c927542fbaa5', 'e77578127014ecf2', 'e798279a6a95c812', 'e850724ff75b7977', 'e88827eb369fbea3', 'e9a6a3258a8b111d', 'ea79dca666e82bd1', 'ea7d5dd75d2e6750', 'eb202c1b619470c5', 'eb87eb15174fe89f', 'eb8a7e1bc80c74f5', 'ebbc41e4a635dab6', 'ebf403eaac6cb962', 'ebf68f516a109226', 'ecc71a50970a392b', 'ed8120a84634edb7', 'ed91d03a7a7fcd1f', 'ee175ad9f156450b', 'ee305956fcdb25b8', 'ee932f310f41fc86', 'ee98c1421e14b634', 'ef1a67d2b8b07792', 'f0088bee9cbaa968', 'f046339b4a6519d9', 'f087d4a22c066f27', 'f37fbb377100b554', 'f3cca575ff7e90bd', 'f3d201b6e0b2841c', 'f42cede9e63414ab', 'f44a23e1ebe71aab', 'f5ad7c19cc2cb4a7', 'f5fdb387f6b02f4a', 'f6fa7cd1cfe8501f', 'f84ead6543e1d27e', 'f94911a5344dc2b8', 'f9b37865345eea17', 'fa02e9a07cc95b16', 'fa32a91d26db05f5', 'fb3422374bc83102', 'fe31c64cdc38f55e', 'fe8014d662ac23da', 'fec2d231522bf68b', 'ff27a3381de97dde', 'ff9b25b33bcf325e', 'ffd6f39e7842c36b', 'ffe2827c6c23b684'}
# sha256(token)[:16] of identifiers only the removed remake effect code had (remake_fx.cpp's alpha-source and
# default-shader light parts, 11-26)
# (WebGPU/WGSL built-ins SrcAlpha, RG11B10Ufloat, texture_cube, texture_3d omitted)
FX_TOKEN_HASHES = {'3661460cb57bede9', '72b643e5a8bcf0bb', '97723b7a0b4bc72e', 'c810a4aa6e83d31c', 'd4c91b0c596d3836'}
CACHE = re.compile(r"(^|/)remake_shaders[^/]*\.cache$|\.remake\.wgsl$")
TOKEN = re.compile(r"[A-Za-z_][A-Za-z0-9_]{5,}")


def h(tok):
    return hashlib.sha256(tok.encode()).hexdigest()[:16]


def tracked(root):
    try:
        out = subprocess.run(["git", "-C", root, "ls-files", "-z", "--"] + list(ROOTS), capture_output=True,
                             check=True).stdout
        return [p for p in out.decode("utf-8", "replace").split("\0") if p]
    except (OSError, subprocess.CalledProcessError):
        files = []
        for r in ROOTS:
            base = os.path.join(root, r)
            if os.path.isfile(base):
                files.append(r)
                continue
            for d, _, names in os.walk(base):
                files += [os.path.relpath(os.path.join(d, n), root).replace("\\", "/") for n in names]
        return files


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))))
    bad = []
    for rel in tracked(root):
        rel = rel.replace("\\", "/")
        if rel == SELF:
            continue
        if CACHE.search(rel):
            bad.append(f"{rel}: a generated remake shader cache is committed")
            continue
        base = os.path.basename(rel)
        remake = "remake" in base.lower() or "/remake" in rel.lower()
        if remake and base.endswith((".wgsl", ".glsl", ".spv", ".bnsh", ".bfsha")):
            bad.append(f"{rel}: a shader file in a remake look folder")
            continue
        if not rel.endswith(SRC_EXT):
            continue
        try:
            with open(os.path.join(root, rel), encoding="utf-8", errors="replace") as f:
                text = f.read()
        except OSError:
            continue
        for n, line in enumerate(text.splitlines(), 1):
            if remake and rel.endswith((".c", ".cc", ".cpp", ".h", ".hpp", ".inc")) and WGSL.search(line):
                bad.append(f"{rel}:{n}: shader source in a remake file")
            for rx, what in NOTES:
                if rx.search(line):
                    bad.append(f"{rel}:{n}: {what}")
            for tok in TOKEN.findall(line):
                if h(tok) in TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed remake passes")
                elif h(tok) in REVERB_TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed remake reverb")
                elif h(tok) in SUBP_TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed sub-params light code")
                elif h(tok) in CAM_TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed remake road camera")
                elif h(tok) in LIGHT_TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed remake light code")
                elif h(tok) in FX_TOKEN_HASHES:
                    bad.append(f"{rel}:{n}: a token of the removed remake effect code")
            if SUBP_NUM_FILES.search(rel):
                for num in SUBP_NUM.findall(line):
                    if h(num) in SUBP_NUMBER_HASHES:
                        bad.append(f"{rel}:{n}: a number of the removed sub-params light code")
    if bad:
        print(f"remake_shader_lint: {len(bad)} finding(s)")
        for b in bad[:200]:
            print("  " + b)
        return 1
    print("remake_shader_lint: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
