//
// Copyright (c) 2015-2023 VG-Lab/URJC.
//
// Authors: Gael Rial Costas <gael.rial.costas@urjc.es>
//
// This file is part of ViSimpl <https://github.com/vg-lab/visimpl>
//
// This library is free software; you can redistribute it and/or modify it under
// the terms of the GNU Lesser General Public License version 3.0 as published
// by the Free Software Foundation.
//
// This library is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library; if not, write to the Free Software Foundation, Inc.,
// 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

//
// Created by gaelr on 10/10/23.
//

#include "ViSimplModel.h"

rush::Vec4f visimpl::ViSimplModel::getBackgroundColor( ) const
{
  return backgroundColor.as< rush::Vec4f >( );
}

rush::Vec4f visimpl::ViSimplModel::getClippingPlanesColor( ) const
{
  return clippingPlanesColor.as< rush::Vec4f >( );
}

bool visimpl::ViSimplModel::shouldShowFPS( ) const
{
  return showFPS.as< bool >( );
}

bool visimpl::ViSimplModel::shouldShowCurrentTime( ) const
{
  return showCurrentTime.as< bool >( );
}

bool visimpl::ViSimplModel::shouldShowEventActivity( ) const
{
  return showEventActivity.as< bool >( );
}

std::optional< simil::SpikesPlayer* > visimpl::ViSimplModel::getPlayer( ) const
{
  return player.as< std::optional< simil::SpikesPlayer* > >( );
}

void visimpl::ViSimplModel::assignPlayer( simil::SpikesPlayer* p )
{
  if ( p == nullptr )
  {
    player = std::optional< simil::SpikesPlayer* >( );
  }
  else
  {
    player = std::optional< simil::SpikesPlayer* >( p );
  }
}
