/*
 *  Copyright (C) 2026 Team Kodi (https://kodi.tv)
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSE.md for more information.
 */

#include "mocks/kodi/General.h"
#include "../src/iptvsimple/utilities/SettingsMigration.h"

#include <iostream>

using iptvsimple::utilities::SettingsMigration;
using kodi::addon::GlobalSettings;
using kodi::addon::IAddonInstance;

namespace
{
bool Expect(bool condition, const char* message)
{
  if (!condition)
    std::cerr << message << '\n';
  return condition;
}
} // namespace

int main()
{
  GlobalSettings().clear();
  GlobalSettings()["m3uUrl"] = "https://example.test/playlist.m3u";

  IAddonInstance namedInstance;
  namedInstance.SetInstanceSettingString("kodi_addon_instance_name", "Existing instance");
  namedInstance.SetInstanceSettingString("m3uUrl", "https://example.test/instance.m3u");

  if (!Expect(!SettingsMigration::MigrateSettings(namedInstance),
              "An already named instance should not be migrated") ||
      !Expect(namedInstance.GetInstanceSettingString("m3uUrl") ==
                  "https://example.test/instance.m3u",
              "Migration should not overwrite settings on an existing instance"))
    return 1;

  IAddonInstance emptyNameInstance;
  emptyNameInstance.SetInstanceSettingString("kodi_addon_instance_name", "");
  if (!Expect(SettingsMigration::MigrateSettings(emptyNameInstance),
              "An empty instance name should allow migration") ||
      !Expect(emptyNameInstance.GetInstanceSettingString("m3uUrl") ==
                  "https://example.test/playlist.m3u",
              "A non-default legacy setting should be copied") ||
      !Expect(emptyNameInstance.GetInstanceSettingString("kodi_addon_instance_name") ==
                  "Migrated Add-on Config",
              "A migrated instance should receive its migration name"))
    return 1;

  IAddonInstance unnamedInstance;
  if (!Expect(SettingsMigration::MigrateSettings(unnamedInstance),
              "A missing instance name should allow migration"))
    return 1;

  return 0;
}
