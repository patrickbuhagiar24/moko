/*
 *  Copyright (C) 2013 Arne Morten Kvarving
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "AudioDecoder.h"

#include "FileItem.h"
#include "addons/addoninfo/AddonInfo.h"
#include "addons/addoninfo/AddonType.h"
#include "addons/interfaces/AudioEngine.h"
#include "cores/AudioEngine/Utils/AEUtil.h"
#include "filesystem/File.h"
#include "utils/Mime.h"
#include "utils/StringUtils.h"
#include "utils/URIUtils.h"
#include "utils/log.h"

using namespace ADDON;
using namespace KODI::ADDONS;

CAudioDecoder::CAudioDecoder(const AddonInfoPtr& addonInfo)
  : IAddonInstanceHandler(ADDON_INSTANCE_AUDIODECODER, addonInfo)
{
  m_CodecName = addonInfo->Type(AddonType::AUDIODECODER)->GetValue("@name").asString();

  // Create all interface parts independent to make API changes easier if
  // something is added
  m_ifc.audiodecoder = new AddonInstance_AudioDecoder;
  m_ifc.audiodecoder->toAddon = new KodiToAddonFuncTable_AudioDecoder();
  m_ifc.audiodecoder->toKodi = new AddonToKodiFuncTable_AudioDecoder();
  m_ifc.audiodecoder->toKodi->kodiInstance = this;
}

CAudioDecoder::~CAudioDecoder()
{
  DestroyInstance();

  delete m_ifc.audiodecoder->toKodi;
  delete m_ifc.audiodecoder->toAddon;
  delete m_ifc.audiodecoder;
}

bool CAudioDecoder::CreateDecoder()
{
  if (CreateInstance() != ADDON_STATUS_OK)
    return false;

  return true;
}

bool CAudioDecoder::SupportsFile(const std::string& filename)
{
  // Create in case not available, possible as this done by IAddonSupportCheck
  if ((!m_ifc.hdl && !CreateDecoder()) || !m_ifc.audiodecoder->toAddon->supports_file)
    return false;

  return m_ifc.audiodecoder->toAddon->supports_file(m_ifc.hdl, filename.c_str());
}

bool CAudioDecoder::Init(const CFileItem& file, unsigned int filecache)
{
  if (!m_ifc.audiodecoder->toAddon->init)
    return false;


  int channels = -1;
  int sampleRate = -1;
  AudioEngineDataFormat addonFormat = AUDIOENGINE_FMT_INVALID;
  AudioEngineChannel channelList[AUDIOENGINE_CH_MAX] = {AUDIOENGINE_CH_NULL};

  bool ret = m_ifc.audiodecoder->toAddon->init(m_ifc.hdl, file.GetDynPath().c_str(), filecache,
                                               &channels, &sampleRate, &m_bitsPerSample,
                                               &m_TotalTime, &m_bitRate, &addonFormat, channelList);
  if (ret)
  {
    if (channels <= 0 || sampleRate <= 0 || addonFormat == AUDIOENGINE_FMT_INVALID)
    {
      CLog::LogF(LOGERROR, "Addon '{}' returned true without set of needed values", ID());
      return false;
    }

    m_format.m_dataFormat = Interface_AudioEngine::TranslateAEFormatToKodi(addonFormat);
    m_format.m_sampleRate = sampleRate;
    if (channelList[0] != AUDIOENGINE_CH_NULL)
    {
      CAEChannelInfo layout;
      for (const auto& channel : channelList)
      {
        if (channel == AUDIOENGINE_CH_NULL)
          break;
        layout += Interface_AudioEngine::TranslateAEChannelToKodi(channel);
      }

      m_format.m_channelLayout = layout;
    }
    else
      m_format.m_channelLayout = CAEUtil::GuessChLayout(channels);
  }

  return ret;
}

int CAudioDecoder::ReadPCM(uint8_t* buffer, size_t size, size_t* actualsize)
{
  if (!m_ifc.audiodecoder->toAddon->read_pcm)
    return 0;

  return m_ifc.audiodecoder->toAddon->read_pcm(m_ifc.hdl, buffer, size, actualsize);
}

bool CAudioDecoder::Seek(int64_t time)
{
  if (!m_ifc.audiodecoder->toAddon->seek)
    return false;

  m_ifc.audiodecoder->toAddon->seek(m_ifc.hdl, time);
  return true;
}

