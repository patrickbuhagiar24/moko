/*
 *  Copyright (C) 2022-2023 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "GUIGameControllerList.h"

#include "FileItem.h"
#include "ServiceBroker.h"
#include "games/controllers/Controller.h"
#include "games/controllers/listproviders/GUIGameControllerProvider.h"
#include "guilib/GUIListItem.h"
#include "guilib/GUIMessage.h"
#include "peripherals/devices/Peripheral.h"
#include "utils/ItemProperties.h"
#include "utils/Variant.h"

#include <algorithm>
#include <cstdlib>

using namespace KODI;
using namespace GAME;

CGUIGameControllerList::CGUIGameControllerList(int parentID,
                                               int controlID,
                                               float posX,
                                               float posY,
                                               float width,
                                               float height,
                                               ORIENTATION orientation,
                                               uint32_t alignment,
                                               const CScroller& scroller)
  : CGUIListContainer(parentID, controlID, posX, posY, width, height, orientation, scroller, 0),
    m_alignment(alignment)
{
  // Initialize CGUIControl
  ControlType = GUICONTROL_GAMECONTROLLERLIST;
}

CGUIGameControllerList::CGUIGameControllerList(const CGUIGameControllerList& other)
  : CGUIListContainer(other),
    m_alignment(other.m_alignment)
{
  // Initialize CGUIControl
  ControlType = GUICONTROL_GAMECONTROLLERLIST;
}

CGUIGameControllerList* CGUIGameControllerList::Clone(void) const
{
  return new CGUIGameControllerList(*this);
}

void CGUIGameControllerList::UpdateInfo(const CGUIListItem* item)
{
  CGUIListContainer::UpdateInfo(item);
}

void CGUIGameControllerList::UpdatePort(int itemNumber, const std::vector<std::string>& inputPorts)
{
}

void CGUIGameControllerList::UpdatePortIndex(const PERIPHERALS::PeripheralPtr& agentPeripheral,
                                             const std::vector<std::string>& inputPorts)
{
  const std::string portAddress = GetPortAddress(agentPeripheral);

  m_portIndex = -1;

  if (portAddress.empty())
    return;

  // Search ports for input provider's address
  for (size_t i = 0; i < inputPorts.size(); ++i)
  {
    if (inputPorts.at(i) == portAddress)
    {
      // Found port address, record index
      m_portIndex = i;
      break;
    }
  }
}

void CGUIGameControllerList::UpdatePeripheral(const PERIPHERALS::PeripheralPtr& agentPeripheral)
{
  m_peripheralLocation = agentPeripheral->FileLocation();
}

std::string CGUIGameControllerList::GetPortAddress(
    const PERIPHERALS::PeripheralPtr& agentPeripheral)
{
  return "";
}
