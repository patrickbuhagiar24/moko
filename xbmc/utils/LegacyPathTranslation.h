/*
 *  Copyright (C) 2013-2018 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <string>

typedef struct Translator Translator;

class CURL;

/*!
 \brief Translates old internal paths into new ones

 Translates old videodb:// paths which used numbers
 to indicate a specific category to new paths using more descriptive
 strings to indicate categories.
 */
class CLegacyPathTranslation
{
public:
  /*!
   \brief Translates old videodb:// paths to new ones

   \param legacyPath Path in the old videodb:// format using numbers
   \return Path in the new videodb:// format using descriptive strings
   */
  static std::string TranslateVideoDbPath(const CURL& legacyPath);
  static std::string TranslateVideoDbPath(const std::string& legacyPath);
};
