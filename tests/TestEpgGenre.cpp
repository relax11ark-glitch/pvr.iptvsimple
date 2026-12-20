/*
 *  Copyright (C) 2026 Team Kodi (https://kodi.tv)
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSE.md for more information.
 */

#include "../src/iptvsimple/data/EpgGenre.h"

#include <iostream>

int main()
{
  pugi::xml_document document;
  if (!document.load_string("<genre genreId=\"4F\">News</genre>"))
  {
    std::cerr << "Unable to parse combined genre XML\n";
    return 1;
  }

  iptvsimple::data::EpgGenre combinedGenre;
  if (!combinedGenre.UpdateFrom(document.child("genre")) ||
      combinedGenre.GetGenreType() != 0x40 || combinedGenre.GetGenreSubType() != 0x0F ||
      combinedGenre.GetGenreString() != "News")
  {
    std::cerr << "Combined hexadecimal genre ID was not split correctly\n";
    return 1;
  }

  if (!document.load_string("<genre type=\"4\" subtype=\"invalid\">Drama</genre>"))
  {
    std::cerr << "Unable to parse split genre XML\n";
    return 1;
  }

  iptvsimple::data::EpgGenre splitGenre;
  if (!splitGenre.UpdateFrom(document.child("genre")) || splitGenre.GetGenreType() != 4 ||
      splitGenre.GetGenreSubType() != 0 || splitGenre.GetGenreString() != "Drama")
  {
    std::cerr << "Split genre with invalid subtype did not fall back to subtype zero\n";
    return 1;
  }

  if (!document.load_string("<genre type=\"invalid\">Other</genre>"))
  {
    std::cerr << "Unable to parse malformed genre XML\n";
    return 1;
  }

  iptvsimple::data::EpgGenre malformedGenre;
  if (malformedGenre.UpdateFrom(document.child("genre")))
  {
    std::cerr << "Nonnumeric genre type should be rejected\n";
    return 1;
  }

  return 0;
}
