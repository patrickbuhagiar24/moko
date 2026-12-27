/*
 *  Copyright (C) 2005-2018 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "FileItem.h"
#include "FileItemList.h"
#include "playlists/PlayListFileItemClassify.h"
#include "utils/Variant.h"
#include "video/VideoInfoTag.h"

#include <array>

#include <gtest/gtest.h>

using namespace KODI;

struct PlayListClassifyTest
{
  PlayListClassifyTest(std::string path, bool res, std::string mime = "")
    : path(std::move(path)),
      result(res),
      mime(std::move(mime))
  {
  }

  std::string path;
  bool result;
  std::string mime;
};

class PlayListTest : public testing::WithParamInterface<PlayListClassifyTest>, public testing::Test
{
};

TEST_P(PlayListTest, IsPlayList)
{
  const PlayListClassifyTest& param = GetParam();

  CFileItem item(param.path, false);
  if (!param.mime.empty())
    item.SetMimeType(param.mime);

  EXPECT_EQ(PLAYLIST::IsPlayList(item), param.result);
}

const auto playlist_tests = std::array{
    PlayListClassifyTest{"/home/user/video.avi", false},
    PlayListClassifyTest{"/home/user/video.avi", false, "video/avi"},
    PlayListClassifyTest{"https://some.where/foo.m3u8", false},
    PlayListClassifyTest{"https://some.where/something", true, "audio/x-pn-realaudio"},
    PlayListClassifyTest{"https://some.where/something", true, "playlist"},
    PlayListClassifyTest{"https://some.where/something", true, "audio/x-mpegurl"},
    PlayListClassifyTest{"/home/user/video.m3u", true},
    PlayListClassifyTest{"/home/user/video.m3u8", true},
    PlayListClassifyTest{"/home/user/video.b4s", true},
    PlayListClassifyTest{"/home/user/video.pls", true},
    PlayListClassifyTest{"/home/user/video.strm", true},
    PlayListClassifyTest{"/home/user/video.wpl", true},
    PlayListClassifyTest{"/home/user/video.asx", true},
    PlayListClassifyTest{"/home/user/video.ram", true},
    PlayListClassifyTest{"/home/user/video.url", true},
    PlayListClassifyTest{"/home/user/video.pxml", true},
    PlayListClassifyTest{"/home/user/video.xspf", true},
};

INSTANTIATE_TEST_SUITE_P(TestPlayListFileItemClassify,
                         PlayListTest,
                         testing::ValuesIn(playlist_tests));

TEST(TestPlayListFileItemClassify, IsSmartPlayList)
{
  CFileItem item("/some/where.avi", false);
  EXPECT_FALSE(PLAYLIST::IsSmartPlayList(item));
  item.SetProperty("library.smartplaylist", true);
  EXPECT_TRUE(PLAYLIST::IsSmartPlayList(item));

  CFileItem item2("/some/where.xsp", false);
  EXPECT_TRUE(PLAYLIST::IsSmartPlayList(item2));
  CFileItem item3("/some/where.xsp", true);
  EXPECT_TRUE(PLAYLIST::IsSmartPlayList(item3));
}

TEST(TestPlayListFileItemClassify, HoldsEntries)
{
  EXPECT_TRUE(PLAYLIST::HoldsEntries(CFileItem("/some/where.xsp", false)));
  EXPECT_FALSE(PLAYLIST::HoldsEntries(CFileItem("/some/where.flac", false)));
  EXPECT_TRUE(PLAYLIST::HoldsEntries(CFileItem("/some/where.m3u", false)));

  EXPECT_TRUE(PLAYLIST::HoldsEntries(CFileItem("/roms/game.m3u", false)));
}


TEST(TestPlayListFileItemClassify, TypeForAnOrdinaryItemFollowsWhatItHolds)
{
  EXPECT_EQ(PLAYLIST::Video, PLAYLIST::TypeFor(CFileItem("/home/user/a.avi", false)));
  EXPECT_EQ(PLAYLIST::Audio, PLAYLIST::TypeFor(CFileItem("/home/user/a.mp3", false)));
  EXPECT_EQ(PLAYLIST::Video, PLAYLIST::TypeFor(CFileItem("/home/user/unknown", false)));
}

TEST(TestPlayListFileItemClassify, StreamsOfAnOrdinaryItem)
{
  EXPECT_EQ(MEDIA::Streams::VideoAndAudio,
            PLAYLIST::StreamsOf(CFileItem("/home/user/a.avi", false)));
  EXPECT_EQ(MEDIA::Streams::Audio, PLAYLIST::StreamsOf(CFileItem("/home/user/a.mp3", false)));
  EXPECT_EQ(MEDIA::Streams::Video, PLAYLIST::StreamsOf(CFileItem("/home/user/a.jpg", false)));
  EXPECT_FALSE(PLAYLIST::StreamsOf(CFileItem("/home/user/unknown", false)));
}

TEST(TestPlayListFileItemClassify, ItemsNobodyPlacedChooseVideoIfAnyIsVideo)
{
  CFileItemList music;
  music.Add(std::make_shared<CFileItem>("/music/one.flac", false));
  music.Add(std::make_shared<CFileItem>("/music/two.mp3", false));
  EXPECT_EQ(PLAYLIST::Audio, PLAYLIST::TypeFor(music));

  CFileItemList mixed;
  mixed.Add(std::make_shared<CFileItem>("/music/one.flac", false));
  mixed.Add(std::make_shared<CFileItem>("/video/one.mkv", false));
  EXPECT_EQ(PLAYLIST::Video, PLAYLIST::TypeFor(mixed));
}

TEST(TestPlayListFileItemClassify, EntriesThatSayNothingFollowTheirSource)
{
  CFileItemList silent;
  silent.Add(std::make_shared<CFileItem>("plugin://plugin.video.x/play?id=1", false));
  EXPECT_EQ(PLAYLIST::Video, PLAYLIST::TypeFor(silent)) << "with no source, as a single item does";

  CFileItem film("/films/movie.strm", false);
  film.GetVideoInfoTag()->m_strTitle = "Film";
  EXPECT_EQ(PLAYLIST::Video, PLAYLIST::TypeFor(silent, film));

  CFileItem album("/music/album.flac", false);
  EXPECT_EQ(PLAYLIST::Audio, PLAYLIST::TypeFor(silent, album));

  CFileItemList music;
  music.Add(std::make_shared<CFileItem>("/music/one.flac", false));
  EXPECT_EQ(PLAYLIST::Audio, PLAYLIST::TypeFor(music, film)) << "an entry that says wins";
}

