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
// Created by gaelr on 10/07/23.
//

#include "PerformanceComponent.h"
#include <set>

namespace visimpl
{

  void PerformanceComponent::onUpdate( float delta )
  {
    auto info = getApplication( )->getCurrentFrameInformation( );
    _delays.push_back( info.lastFrameProcessTime );
    if ( _delays.size( ) > 1000 )
    {
      _delays.pop_front( );
    }

    _timeBeforeUpdate -= delta;
    if ( _timeBeforeUpdate <= 0.0f )
    {
      _timeBeforeUpdate = UPDATE_DELAY;
      computeAverages( );
    }

    ImGui::Begin( "Performance" );
    ImGui::Text( "Press 'R' to reset" );

    ImGui::Text( "Average 100%%: %.2f FPS" , 1.0f / _average );
    ImGui::Text( "Average 10%%: %.2f FPS" , 1.0f / _average10 );
    ImGui::Text( "Average 1%%: %.2f FPS" , 1.0f / _average1 );

    ImGui::End( );
  }

  void PerformanceComponent::computeAverages( )
  {
    std::set< float , std::greater< >> sorted(
      _delays.begin( ) , _delays.end( ));

    // Total average
    _average = average( sorted.cbegin( ) , sorted.size( ));

    // 10% greater average
    _average10 = average( sorted.cbegin( ) , sorted.size( ) / 10 );

    // 1% greater average
    _average1 = average( sorted.cbegin( ) , sorted.size( ) / 100 );
  }

  void PerformanceComponent::onKey( const neon::KeyboardEvent& event )
  {
    if ( event.key == neon::KeyboardKey::R &&
         event.action == neon::KeyboardAction::PRESS )
    {
      _delays.clear( );
    }
  }

}
