/*
 *  Minimal Kodi addon API stub used by the settings migration unit test.
 */
#pragma once

#include <cstdlib>
#include <map>
#include <string>

namespace kodi
{
namespace addon
{
inline std::map<std::string, std::string>& GlobalSettings()
{
  static std::map<std::string, std::string> settings;
  return settings;
}

inline bool CheckSettingString(const char* key, std::string& value)
{
  const auto found = GlobalSettings().find(key);
  if (found == GlobalSettings().end())
    return false;
  value = found->second;
  return true;
}

inline bool CheckSettingInt(const char* key, int& value)
{
  const auto found = GlobalSettings().find(key);
  if (found == GlobalSettings().end())
    return false;
  value = std::atoi(found->second.c_str());
  return true;
}

inline bool CheckSettingFloat(const char* key, float& value)
{
  const auto found = GlobalSettings().find(key);
  if (found == GlobalSettings().end())
    return false;
  value = std::strtof(found->second.c_str(), nullptr);
  return true;
}

inline bool CheckSettingBoolean(const char* key, bool& value)
{
  const auto found = GlobalSettings().find(key);
  if (found == GlobalSettings().end())
    return false;
  value = found->second == "true" || found->second == "1";
  return true;
}

class IAddonInstance
{
public:
  bool CheckInstanceSettingString(const char* key, std::string& value) const
  {
    const auto found = m_settings.find(key);
    if (found == m_settings.end())
      return false;
    value = found->second;
    return true;
  }

  void SetInstanceSettingString(const char* key, const std::string& value)
  {
    m_settings[key] = value;
  }
  void SetInstanceSettingInt(const char* key, int value)
  {
    m_settings[key] = std::to_string(value);
  }
  void SetInstanceSettingFloat(const char* key, float value)
  {
    m_settings[key] = std::to_string(value);
  }
  void SetInstanceSettingBoolean(const char* key, bool value)
  {
    m_settings[key] = value ? "true" : "false";
  }

  const std::string& GetInstanceSettingString(const char* key) const
  {
    static const std::string empty;
    const auto found = m_settings.find(key);
    return found == m_settings.end() ? empty : found->second;
  }

private:
  std::map<std::string, std::string> m_settings;
};
} // namespace addon
} // namespace kodi
