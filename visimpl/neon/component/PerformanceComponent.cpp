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

void PerformanceComponent::onUpdate( float )
{
  auto info = getApplication( )->getCurrentFrameInformation( );
  _delays.push_back( info.lastFrameProcessTime );
}

void PerformanceComponent::onKey( const neon::KeyboardEvent& event )
{
  if ( event.key == neon::KeyboardKey::R &&
       event.action == neon::KeyboardAction::PRESS )
  {
    std::cout << "Performance reset!" << std::endl;
    _delays.clear( );
  }

  if ( event.key == neon::KeyboardKey::P &&
       event.action == neon::KeyboardAction::PRESS )
  {
    std::sort( _delays.begin( ) , _delays.end( ) , std::greater<>( ));

    // Total average
    float avg = average( _delays.cbegin( ) , _delays.cend( ));

    // 10% greater average
    auto end = _delays.cbegin( ) + _delays.size( ) / 10;
    float avg10 = average( _delays.cbegin( ) , end );

    // 1% greater average
    end = _delays.cbegin( ) + _delays.size( ) / 100;
    float avg100 = average( _delays.cbegin( ) , end );

    std::cout << avg * 1000.0f << std::endl;
    std::cout << avg10 * 1000.0f << std::endl;
    std::cout << avg100 * 1000.0f << std::endl;
  }
}
