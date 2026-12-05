#pragma once
#include "esphome.h"
#include "esphome/components/json/json_util.h"
#include <vector>
#include "camera_retry.h"

// Camera IDs originate in the HA phonebook; never accept a URL from a contact.
namespace contact_camera {
struct Contact { std::string id, name, camera; };
inline std::vector<Contact> contacts;
inline bool visible = false;
inline uint32_t last_frame = 0;
inline std::string active_camera;
// The VoIP on_* triggers supply the remote peer for BOTH call directions.
// get_caller() is the local device during an outgoing call.
inline std::string call_peer;
inline RetryState retry;
inline bool valid_camera(const std::string &s) {
  if (s.rfind("camera.", 0) != 0 || s.size() <= 7 || s.size() > 128) return false;
  for (size_t i = 7; i < s.size(); ++i)
    if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= '0' && s[i] <= '9') || s[i] == '_')) return false;
  return true;
}
inline void roster(const std::string &value) {
  contacts.clear();
  if (value.size() > 65536) return;
  esphome::json::parse_json(value, [](JsonObject root) {
    const JsonArray entries = root["contacts"].as<JsonArray>();
    for (JsonObject c : entries) {
      if (contacts.size() >= 64) break;
      std::string cam = c["metadata"]["camera_entity_id"] | "";
      if (!valid_camera(cam) || !(c["enabled"] | true)) continue;
      contacts.push_back({c["id"] | "", c["name"] | "", cam});
    }
    return true;
  });
}
inline std::string camera_for(const std::string &peer) {
  std::string result;
  for (const auto &c : contacts) {
    if (peer.empty() || (peer != c.id && peer != c.name)) continue;
    if (!result.empty() && result != c.camera) return {}; // Ambiguous names: no wrong visitor image.
    result = c.camera;
  }
  return result;
}
inline void select(const std::string &peer, esphome::online_image::OnlineImage *image) {
  const auto camera = camera_for(peer);
  if (camera == active_camera) return;
  image->release(); // Cancel old download before changing peer.
  visible = false;
  last_frame = 0;
  active_camera = camera;
  if (!retry.blocked) retry.reset();
  ESP_LOGI("contact_camera", "Peer: %s; camera: %s", peer.c_str(), camera.empty() ? "none" : camera.c_str());
}
}  // namespace contact_camera
