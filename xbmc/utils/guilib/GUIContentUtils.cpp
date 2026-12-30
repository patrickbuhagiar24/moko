/*
 *  Copyright (C) 2023 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "GUIContentUtils.h"

#include "FileItem.h"
#include "ServiceBroker.h"
#include "addons/gui/GUIDialogAddonInfo.h"
#include "video/VideoInfoTag.h"
#include "video/dialogs/GUIDialogVideoInfo.h"

using namespace KODI::UTILS::GUILIB;

bool CGUIContentUtils::HasInfoForItem(const CFileItem& item)
{
  if (item.HasVideoInfoTag())
  {
    switch (item.GetVideoInfoTag()->GetMediaType())
    {
      case KODI::MEDIA::TYPE::VIDEO:
      case KODI::MEDIA::TYPE::MOVIE:
      case KODI::MEDIA::TYPE::VIDEO_COLLECTION:
      case KODI::MEDIA::TYPE::TV_SHOW:
      case KODI::MEDIA::TYPE::SEASON:
      case KODI::MEDIA::TYPE::EPISODE:
      case KODI::MEDIA::TYPE::MUSIC_VIDEO:
        return true;
      default:
        return false;
    }
  }

  return item.HasAddonInfo();
}

bool CGUIContentUtils::ShowInfoForItem(const CFileItem& item)
{
  if (item.HasAddonInfo())
  {
    return CGUIDialogAddonInfo::ShowForItem(std::make_shared<CFileItem>(item));
  }
  else if (item.HasVideoInfoTag())
  {
    CGUIDialogVideoInfo::ShowFor(item);
    return true;
  }
  return false;
}
