/*
 *  Copyright (C) 2005-2018 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "SourceType.h"
#include "URL.h"
#include "XBDateTime.h"
#include "guilib/GUIListItem.h"
#include "utils/IArchivable.h"
#include "utils/ISerializable.h"
#include "utils/ISortable.h"
#include "utils/LockInfo.h"
#include "utils/SortUtils.h"
#include "utils/XTimeUtils.h"

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>

class CBookmark;
class CCueDocument;
class CFileItemList;
class CMediaSource;
class CVariant;
class CVideoInfoTag;
class IEvent;

namespace ADDON
{
class IAddon;
}

enum class VideoDbContentType;

enum class FileFolderType
{
  ALWAYS = 1 << 0,
  ONCLICK = 1 << 1,
  ONBROWSE = 1 << 2,

  MASK_ALL = 0xff,
  MASK_ONCLICK = ALWAYS | ONCLICK,
  MASK_ONBROWSE = ALWAYS | ONCLICK | ONBROWSE,
};

enum class MultipleEpisodes
{
  DONT_GROUP_MULTIPLE_EPISODES = 0,
  GROUP_MULTIPLE_EPISODES
};

/* special startoffset used to indicate that we wish to resume */
constexpr int STARTOFFSET_RESUME = -1;

/*!
  \brief Represents a file on a share
  \sa CFileItemList
  */
class CFileItem : public CGUIListItem, public IArchivable, public ISerializable, public ISortable
{
public:
  CFileItem();
  CFileItem(const CFileItem& item);
  //! \brief A copy of item that refers to path instead
  CFileItem(const CFileItem& item, std::string_view path);
  explicit CFileItem(const CGUIListItem& item);
  explicit CFileItem(const std::string& strLabel);
  explicit CFileItem(const char* strLabel);
  //! \brief An item with path and label. Unlike CFileItem(path, isFolder), nothing is derived
  //! from the path.
  CFileItem(std::string_view path, std::string_view label);
  //! \brief Keeps a string literal label from choosing CFileItem(std::string_view, bool)
  CFileItem(std::string_view path, const char* label) : CFileItem(path, std::string_view{label}) {}
  CFileItem(const CURL& path, bool bIsFolder);
  CFileItem(std::string_view strPath, bool bIsFolder);
  explicit CFileItem(const CVideoInfoTag& movie);
  //! \brief An item filled in from the tag like CFileItem(tag), that refers to path instead
  CFileItem(std::string_view path, const CVideoInfoTag& tag);
  explicit CFileItem(const CMediaSource& share);
  explicit CFileItem(const std::shared_ptr<const ADDON::IAddon>& addonInfo);
  CFileItem(std::string_view path, const std::shared_ptr<const ADDON::IAddon>& addonInfo);
  explicit CFileItem(const std::shared_ptr<const IEvent>& eventLogEntry);

  ~CFileItem() override;
  CGUIListItem* Clone() const override { return new CFileItem(*this); }

  const CURL& GetURL() const;
  bool IsURL(const CURL& url) const;
  const std::string& GetPath() const;
  bool IsPath(const std::string& path, bool ignoreURLOptions = false) const;

  const CURL& GetDynURL() const;
  void SetDynURL(const CURL& url);
  const std::string &GetDynPath() const;
  void SetDynPath(std::string path);
  bool HasDynPath() const;

  CFileItem& operator=(const CFileItem& item);
  void Archive(CArchive& ar) override;
  void Serialize(CVariant& value) const override;
  void ToSortable(SortItem &sortable, Field field) const override;
  void ToSortable(SortItem &sortable, const Fields &fields) const;
  bool IsFileItem() const override { return true; }

  bool Exists(bool bUseCache = true) const;

  /*!
   \brief Check whether an item is a picture item. Note that this returns true for
    anything with a picture info tag, so that may include eg. folders.
   \return true if item is picture, false otherwise.
   */

  /*!
   \brief Check whether an item is 'deleted' (for example, a trashed pvr recording).
   \return true if item is 'deleted', false otherwise.
   */
  bool IsDeleted() const;
  bool IsPicture() const;
  bool IsAudio() const;
  bool IsLiveTV() const;
  bool IsInProgressPVRRecording() const;
  bool IsUsablePVRRecording() const;

  bool IsLibraryFolder() const;
  bool IsStrm() const;
  bool IsPythonScript() const;
  bool IsPlugin() const;
  bool IsScript() const;
  bool IsAddonsPath() const;
  bool IsSourcesPath() const;
  bool IsNFO() const;
  bool IsDiscImage() const;
  bool IsOpticalMediaFile() const;
  bool IsBluray() const;
  bool IsRAR() const;
  bool IsAPK() const;
  bool IsZIP() const;
  bool IsCBZ() const;
  bool IsCBR() const;
  bool IsISO9660() const;
  bool IsDVD() const;
  bool IsOnDVD() const;
  bool IsHD() const;
  bool IsNfs() const;
  bool IsSmb() const;
  bool IsURL() const;
  bool IsStack() const;
  bool IsFavourite() const;
  bool IsMultiPath() const;
  bool IsType(const char *ext) const;
  bool IsVirtualDirectoryRoot() const;
  bool IsReadOnly() const;
  bool CanQueue() const;
  void SetCanQueue(bool bYesNo);
  bool IsParentFolder() const;
  bool IsFileFolder(FileFolderType types = FileFolderType::MASK_ALL) const;
  bool IsRemovable() const;
  bool IsRSS() const;
  bool IsAndroidApp() const;

  bool HasVideoVersions() const;
  bool HasVideoExtras() const;

  void RemoveExtension();
  void CleanString();
  void SetFileSizeLabel();
  void SetLabel(const std::string &strLabel) override;
  VideoDbContentType GetVideoContentType() const;
  bool IsLabelPreformatted() const { return m_bLabelPreformatted; }
  void SetLabelPreformatted(bool bYesNo) { m_bLabelPreformatted=bYesNo; }
  const std::string& GetDVDLabel() const { return m_strDVDLabel; }
  void SetDVDLabel(std::string_view label) { m_strDVDLabel = label; }
  bool IsShareOrDrive() const { return m_bIsShareOrDrive; }
  void SetIsShareOrDrive(bool set) { m_bIsShareOrDrive = set; }
  SourceType GetDriveType() const { return m_iDriveType; }
  void SetDriveType(SourceType driveType) { m_iDriveType = driveType; }
  const CDateTime& GetDateTime() const { return m_dateTime; }
  void SetDateTime(const CDateTime& dateTime) { m_dateTime = dateTime; }
  void SetDateTime(time_t dateTime) { m_dateTime = dateTime; }
  void SetDateTime(KODI::TIME::SystemTime dateTime) { m_dateTime = dateTime; }
  void SetDateTime(KODI::TIME::FileTime dateTime) { m_dateTime = dateTime; }
  int64_t GetSize() const { return m_dwSize; }
  void SetSize(int64_t size) { m_dwSize = size; }
  const std::string& GetTitle() const { return m_strTitle; }
  void SetTitle(std::string_view title) { m_strTitle = title; }
  int GetProgramCount() const { return m_programCount; }
  void SetProgramCount(int count) { m_programCount = count; }
  int GetDepth() const { return m_depth; }
  void SetDepth(int depth) { m_depth = depth; }
  int GetStartPartNumber() const { return m_lStartPartNumber; }
  void SetStartPartNumber(int number) { m_lStartPartNumber = number; }
  bool SortsOnTop() const { return m_specialSort == SortSpecial::TOP; }
  bool SortsOnBottom() const { return m_specialSort == SortSpecial::BOTTOM; }
  void SetSpecialSort(SortSpecial sort) { m_specialSort = sort; }

  bool HasVideoInfoTag() const;

  CVideoInfoTag* GetVideoInfoTag();

  const CVideoInfoTag* GetVideoInfoTag() const;

  /*!
   \brief return the item to play. will be almost 'this', but can be different (e.g. "Play recording" from PVR EPG grid window)
   \return the item to play
   */
  CFileItem GetItemToPlay() const;

  /*!
   \brief Test if this item has a valid resume point set.
   \return True if this item has a resume point and it is set, false otherwise.
   */
  bool IsResumePointSet() const;

  /*!
   \brief Return the current resume time.
   \return The time in seconds from the start to resume playing from.
   */
  double GetCurrentResumeTime() const;

  /*!
   \brief Return the current resume time and part.
   \param startOffset will be filled with the resume time offset in seconds if item has a resume point set, is unchanged otherwise
   \param partNumber will be filled with the part number if item has a resume point set, is unchanged otherwise
   \return True if the item has a resume point set, false otherwise.
   */
  bool GetCurrentResumeTimeAndPartNumber(int64_t& startOffset, int& partNumber) const;

  /*!
   * \brief Test if this item type can be resumed.
   * \return True if this item is a folder and has at least one child with a partway resume bookmark
   * or at least one unwatched child or if it is not a folder, if it has a partway resume bookmark,
   * false otherwise.
   */
  bool IsResumable() const;

  /*!
   * \brief Get the offset where start the playback.
   * \return The offset value as ms.
   *         Can return also special value -1, see define STARTOFFSET_RESUME.
   */
  int64_t GetStartOffset() const { return m_lStartOffset; }

  /*!
   * \brief Set the offset where start the playback.
   * \param offset Set the offset value as ms,
                   or the special value STARTOFFSET_RESUME.
   */
  void SetStartOffset(const int64_t offset) { m_lStartOffset = offset; }

  /*!
   * \brief Get the end offset.
   * \return The offset value as ms.
   */
  int64_t GetEndOffset() const { return m_lEndOffset; }

  /*!
   * \brief Set the end offset.
   * \param offset Set the offset as ms.
   */
  void SetEndOffset(const int64_t offset) { m_lEndOffset = offset; }

  bool HasAddonInfo() const { return m_addonInfo != nullptr; }
  inline std::shared_ptr<const ADDON::IAddon> GetAddonInfo() const { return m_addonInfo; }


  /*! \brief Assemble the filename of a particular piece of local artwork for an item,
             and check for file existence.
   \param artFile the art file to search for.
   \param useFolder whether to look in the folder for the art file.
   \return the path to the local artwork if it exists, empty otherwise.
   \sa GetLocalArt
   */
  std::string FindLocalArt(const std::string &artFile, bool useFolder) const;

  /*! \brief Whether or not to skip searching for local art.
   \return true if local art should be skipped for this item, false otherwise.
   \sa GetLocalArt, FindLocalArt
   */
  bool SkipLocalArt() const;

  /*! \brief Get the thumb for the item, but hide it to prevent spoilers if
             the user has set 'Show information for unwatched items' appropriately.
   \param item the item to get the thumb image for.
   \return fanart or spoiler overlay if item is an unwatched episode, thumb art otherwise.
   */
  std::string GetThumbHideIfUnwatched(const CFileItem* item) const;

  // Gets the correct movie title
  std::string GetMovieName(bool bUseFolderNames = false, int depth = 0) const;

  /*! \brief Find the base movie path (i.e. the item the user expects us to use to lookup the movie)
   For folder items, with "use foldernames for lookups" it returns the folder.
   Regardless of settings, for VIDEO_TS/BDMV it returns the parent of the VIDEO_TS/BDMV folder (if present)

   \param useFolderNames whether we're using foldernames for lookups
   \return the base movie folder
   */
  std::string GetBaseMoviePath(bool useFolderNames) const;


  /*! \brief Get the path where we expect local metadata to reside.
   For a folder, this is just the existing path (eg tvshow folder)
   For a file, this is the parent path, with exceptions made for VIDEO_TS and BDMV files

   Three cases are handled:

     /foo/bar/movie_name/file_name          -> /foo/bar/movie_name/
     /foo/bar/movie_name/VIDEO_TS/file_name -> /foo/bar/movie_name/
     /foo/bar/movie_name/BDMV/file_name     -> /foo/bar/movie_name/

     \sa URIUtils::GetParentPath
   */
  std::string GetLocalMetadataPath() const;

  /*! \brief Get the path that should be used as the anchor for associated subtitles.
   This is usually the resolved playback path, except for .strm items where subtitles
   should be associated with the local .strm file rather than its resolved target URL.
   */
  std::string GetSubtitleAnchorPath() const;


  /*! \brief Load detailed data for an item constructed with only a path and a folder flag
   Fills item's video info tag, sets item properties.

   \return true on success, false otherwise.
   */
  bool LoadDetails();

  /* Returns the content type of this item if known */
  const std::string& GetMimeType() const { return m_mimetype; }

  /* sets the mime-type if known beforehand */
  void SetMimeType(std::string_view mimetype) { m_mimetype = mimetype; }

  /*! \brief Resolve the MIME type based on file extension or a web lookup
   If m_mimetype is already set (non-empty), this function has no effect. For
   http:// and shout:// streams, this will query the stream (blocking operation).
   Set lookup=false to skip any internet lookups and always return immediately.
   */
  void FillInMimeType(bool lookup = true);

  /*!
  \brief Some sources do not support HTTP HEAD request to determine i.e. mime type
  \return false if HEAD requests have to be avoided
  */
  bool ContentLookup() const { return m_doContentLookup; }

  /*!
   \brief (Re)set the mime-type for internet files if allowed (m_doContentLookup)
   Some sources do not support HTTP HEAD request to determine i.e. mime type
   */
  void SetMimeTypeForInternetFile();

  /*!
   *\brief Lookup via HTTP HEAD request might not be needed, use this setter to
   * disable ContentLookup.
   */
  void SetContentLookup(bool enable) { m_doContentLookup = enable; }

  /* general extra info about the contents of the item, not for display */
  void SetExtraInfo(std::string_view info) { m_extrainfo = info; }
  const std::string& GetExtraInfo() const { return m_extrainfo; }

  /*! \brief Update an item with information from another item
   We take metadata information from the given item and supplement the current item
   with that info.  If tags exist in the new item we use the entire tag information.
   Properties are appended, and labels, thumbnail and icon are updated if non-empty
   in the given item.
   \param item the item used to supplement information
   \param replaceLabels whether to replace labels (defaults to true)
   \param replaceEpisodes whether to list all episodes on multi-episode disc (defaults to not)
   */
  void UpdateInfo(
      const CFileItem& item,
      bool replaceLabels = true,
      MultipleEpisodes replaceEpisodes = MultipleEpisodes::DONT_GROUP_MULTIPLE_EPISODES);

  /*! \brief Merge an item with information from another item
  We take metadata/art information from the given item and supplement the current
  item with that info. If tags exist in the new item we only merge the missing
  tag information. Properties are appended, and labels are updated if non-empty
  in the given item.
  */
  void MergeInfo(const CFileItem &item);

  bool IsSamePath(const CFileItem *item) const;


  /*! \brief Sets details using the information from the CVideoInfoTag object
   Sets the videoinfotag and uses its information to set the label and path.
   \param video video details to use and set
   */
  void SetFromVideoInfoTag(const CVideoInfoTag &video);
  /*!
  \brief Retrieve item's lock information, like lock code, lock mode, etc.
  \return The lock information
  */
  KODI::UTILS::CLockInfo& GetLockInfo() { return m_lockInfo; }

  /*!
  \brief Retrieve item's lock information, like lock code, lock mode, etc.
  \return The lock information
  */
  const KODI::UTILS::CLockInfo& GetLockInfo() const { return m_lockInfo; }

  void SetCueDocument(const std::shared_ptr<CCueDocument>& cuePtr);
  void LoadEmbeddedCue();
  bool HasCueDocument() const;
  bool LoadTracksFromCueDocument(CFileItemList& scannedItems);

protected:
  //! \brief The path of an item is given on construction, only derived classes can change it
  void SetPath(std::string path);

private:
  /*! \brief Recalculate item's MIME type if it is not set or is set to "application/octet-stream".
   Resolve the MIME type based on file extension or a web lookup.
   \sa FillInMimeType
   */
  void UpdateMimeType(bool lookup = true);

  /*!
   \brief Return the current resume point for this item.
   \return The resume point.
   */
  CBookmark GetResumePoint() const;

  /*!
   \brief Return \p url, parsing \p path into it on first use. \p valid records whether \p url is
   filled.

   The getters are const but fill their cache, so two readers are really two writers. Double-checked
   locking keeps the already-filled case a single atomic load.
   \sa GetURL, GetDynURL
   */
  const CURL& GetCachedURL(CURL& url, std::atomic_bool& valid, const std::string& path) const;

  /*! \brief Mark both parsed URLs stale, so the next getter re-parses them. */
  void InvalidateCachedURLs();

  mutable std::mutex m_urlMutex; ///< guards the first fill of the URLs below
  /// \brief Lazily parsed paths, readable only while their flag is set.
  mutable std::atomic_bool m_urlPathValid{false};
  mutable std::atomic_bool m_urlDynPathValid{false};
  mutable CURL m_urlPath;
  mutable CURL m_urlDynPath;
  std::string m_strPath;            ///< complete path to item
  std::string m_strDynPath;

  bool m_bIsShareOrDrive{false}; ///< is this a root share/drive
  /// If \e m_bIsShareOrDrive is \e true, use to get the share type.
  /// Types see: CMediaSource::m_iDriveType
  SourceType m_iDriveType{SourceType::UNKNOWN};
  CDateTime m_dateTime; ///< file creation date & time
  int64_t m_dwSize{0}; ///< file size (0 for folders)
  std::string m_strDVDLabel;
  std::string m_strTitle;
  int m_programCount{0};
  int m_depth{1};
  int m_lStartPartNumber{1};
  KODI::UTILS::CLockInfo m_lockInfo;
  SortSpecial m_specialSort{SortSpecial::NONE};
  bool m_bIsParentFolder{false};
  bool m_bCanQueue{true};
  bool m_bLabelPreformatted{false};
  std::string m_mimetype;
  std::string m_extrainfo;
  bool m_doContentLookup{true};
  CVideoInfoTag* m_videoInfoTag{nullptr};
  std::shared_ptr<const ADDON::IAddon> m_addonInfo;
  std::shared_ptr<const IEvent> m_eventLogEntry;
  int64_t m_lStartOffset{0};
  int64_t m_lEndOffset{0};

  std::shared_ptr<CCueDocument> m_cueDocument;
};

/*!
  \brief A shared pointer to CFileItem
  \sa CFileItem
  */
using CFileItemPtr = std::shared_ptr<CFileItem>;
