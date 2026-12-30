/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "FileItem.h"
#include "dbwrappers/test/DatabaseTestUtils.h"
#include "utils/Artwork.h"
#include "utils/StringUtils.h"
#include "utils/URIUtils.h"
#include "video/VideoDatabase.h"
#include "video/VideoInfoTag.h"

#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace KODI::TEST
{
/*!
 * \brief The details of the video at \p fileAndPath as a scan gives them, its paths added to \p db
 * as a scan adds them. It is titled \p title, or with its file name.
 */
inline CVideoInfoTag VideoTag(CVideoDatabase& db,
                              const std::string& fileAndPath,
                              const std::string& title = "")
{
  CVideoInfoTag tag;
  tag.m_strTitle = title.empty() ? URIUtils::GetFileName(fileAndPath) : title;
  tag.m_strFileNameAndPath = fileAndPath;
  tag.m_strPath = URIUtils::GetDirectory(fileAndPath);
  tag.m_basePath = CFileItem(fileAndPath, false).GetBaseMoviePath(false);
  tag.m_parentPathID = db.AddPath(URIUtils::GetParentPath(tag.m_basePath));
  return tag;
}

//! \return the movie's id; it is in \p set unless that is empty
inline int AddMovie(CVideoDatabase& db,
                    const std::string& fileAndPath,
                    const std::string& title = "",
                    const std::string& set = "")
{
  CVideoInfoTag tag{VideoTag(db, fileAndPath, title)};
  if (!set.empty())
    tag.SetSet(set);
  return db.SetDetailsForMovie(tag, ART::Artwork{});
}

//! \return the id of the show in \p folders, the first its own, with whatever else \p details holds
inline int AddTvShow(CVideoDatabase& db,
                     const std::string& title,
                     const std::vector<std::string>& folders,
                     CVideoInfoTag details = {})
{
  details.m_strTitle = title;
  details.m_strPath = folders.front();
  return db.SetDetailsForTvShow(folders, details, ART::Artwork{}, ART::SeasonsArtwork{});
}

//! \return the id of the show's episode \p episode of season 1
inline int AddEpisode(CVideoDatabase& db,
                      int idShow,
                      const std::string& fileAndPath,
                      int episode,
                      const std::string& title = "")
{
  CVideoInfoTag tag{VideoTag(db, fileAndPath, title)};
  tag.m_iSeason = 1;
  tag.m_iEpisode = episode;
  return db.SetDetailsForEpisode(tag, ART::Artwork{}, idShow);
}
} // namespace KODI::TEST

/*!
 * \brief A video library of its own for a test, which code that opens the
 * library itself then reads.
 */
class CTestLibrary
{
public:
  explicit CTestLibrary(const std::string& name)
    : m_video(&CAdvancedSettings::m_databaseVideo, name + "Video")
  {
  }

  CVideoDatabase& Video() { return m_video.Get(); }

  int AddMovie(const std::string& title, const std::string& set = "")
  {
    return KODI::TEST::AddMovie(Video(), "/videos/movies/" + title + ".mkv", title, set);
  }

  int AddTvShow(const std::string& title)
  {
    return KODI::TEST::AddTvShow(Video(), title, {ShowPath(title)});
  }

  int AddEpisode(int idShow, const std::string& show, const std::string& title, int episode)
  {
    return KODI::TEST::AddEpisode(Video(), idShow, ShowPath(show) + title + ".mkv", episode, title);
  }

  int AddMusicVideo(const std::string& title, const std::string& artist)
  {
    CVideoInfoTag tag{KODI::TEST::VideoTag(Video(), "/videos/clips/" + title + ".mkv", title)};
    tag.m_artist = {artist};
    return Video().SetDetailsForMusicVideo(tag, KODI::ART::Artwork{});
  }

private:
  static std::string ShowPath(const std::string& show) { return "/videos/tv/" + show + "/"; }


  CScopedTestDatabase<CVideoDatabase> m_video;
};
