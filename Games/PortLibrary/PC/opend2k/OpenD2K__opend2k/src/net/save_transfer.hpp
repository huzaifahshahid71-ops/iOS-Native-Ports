#pragma once
// The in-lobby transfer of a multiplayer save (docs/multiplayer.md section 14 "Saved games"; crc4430, GitHub #67): a
// joiner who does not have the host's `.d2kmp` (LobbySettings::saveHash; LobbyPlayer::haveSave) gets it from the host
// over the same file transfer that sends community maps (net/file_transfer.hpp). The offer is a one-entry
// formats::TransferManifest whose fingerprint is the save's content hash (game::MpSave::contentHash) and whose
// download place is "saves/mp/<name>.d2kmp"; nothing on the wire changes.
//
// The joiner trusts nothing: the offer must be exactly that one entry with a clean name and at most kMpSaveTransferMax
// bytes; the received bytes must have the offered size and FNV-1a hash, decode as a multiplayer save, and give the
// lobby's save hash. Only then is the file written, into the joiner's own saves/mp folder (never anywhere else; a file
// of the same name with other content is kept and the new one gets a "-<hash>" suffix).
// Pure apart from the final write (std::filesystem through platform/safe_fs.hpp); no SDL, no network.

#include "formats/content_transfer.hpp"

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace d2k::net {

inline constexpr std::uint64_t kMpSaveTransferMax = 16ull << 20;  // a multiplayer save (typically well under 1 MB)
inline constexpr const char* kMpSaveRole = "mpsave";             // TransferEntry::role of the save
inline constexpr const char* kMpSaveDest = "saves/mp/";          // TransferEntry::dest prefix

// A save's file name as a safe name in saves/mp: the last path component, only letters, digits, ' ', '-', '_' and
// '.', no leading / trailing dots or spaces, no Windows device names, at most 80 characters before ".d2kmp" (which is
// added when missing). "" when nothing usable is left.
std::string sanitizeMpSaveName(const std::string& name);

// Host: the offer for the save file at `path` (its bytes `bytes`, content hash `saveHash`). refusal set when the file is
// too large or empty.
formats::TransferManifest mpSaveOfferOf(std::uint64_t saveHash, const std::string& path, std::span<const std::uint8_t> bytes);

// Joiner: checks the host's offer for the lobby's save `saveHash`; want = {true} when it can be fetched. False +
// `refusal` when the offer is not exactly one clean save entry within the limit.
bool planMpSaveTransfer(const formats::TransferManifest& offer, std::uint64_t saveHash, std::vector<bool>& want, std::string& refusal);

// Joiner: a received save file - the entry, its size and hash, and that it decodes as a multiplayer save with the
// content hash `saveHash`. False + `error` otherwise.
bool checkMpSaveFile(const formats::TransferManifest& offer, int index, const std::vector<std::uint8_t>& bytes, std::uint64_t saveHash,
                     std::string& error);

// Joiner: writes a checked save into `dir` (the multiplayer saves folder) under the offer's name, or "<stem>-<hash>.d2kmp"
// when a different file already has that name; a file there with the same content hash is kept as it is. Returns the
// path, "" + `error` on failure.
std::string storeMpSaveFile(const std::string& dir, const std::string& name, const std::vector<std::uint8_t>& bytes, std::uint64_t saveHash,
                            std::string& error);

}  // namespace d2k::net
