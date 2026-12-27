/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "FileItem.h"
#include "interfaces/AnnouncementEvents.h"
#include "utils/Variant.h"
#include "video/VideoInfoTag.h"

#include <memory>
#include <string>

#include <gtest/gtest.h>

using namespace ANNOUNCEMENT;

namespace
{
CVariant ItemDataFor(const std::shared_ptr<CFileItem>& item)
{
  return NotificationDataOf(PlayerEvent{EVENT::PLAYER::Play{item, 1, {}}})["item"];
}
} // unnamed namespace

TEST(TestAnnouncementItemData, AnEpisodeCarriesItsShowTitleInCamelCase)
{
  // No database id, so the details travel with the item rather than being left to a lookup.
  CVideoInfoTag tag;
  tag.SetMediaType(KODI::MEDIA::TYPE::EPISODE);
  tag.m_strTitle = "Pilot";
  tag.m_strShowTitle = "The Show";
  tag.m_iSeason = 1;
  tag.m_iEpisode = 1;

  const auto episode{std::make_shared<CFileItem>(tag)};
  episode->SetProperty("database-lookup", false);

  const CVariant item{ItemDataFor(episode)};

  EXPECT_EQ("The Show", item["showTitle"].asString());
  EXPECT_FALSE(item.isMember("showtitle"));
}

