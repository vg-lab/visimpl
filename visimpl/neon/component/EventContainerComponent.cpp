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
// Created by gaelr on 12/10/23.
//

#include "EventContainerComponent.h"

#include <visimpl/ViSimplModel.h>
#include <visimpl/types.h>

namespace visimpl
{

  EventContainerComponent::EventContainerComponent(
    const visimpl::ViSimplModel& model )
    : _model( model )
    , _events( )
  {
  }

  void EventContainerComponent::setEvents( simil::SubsetEventManager* manager )
  {
    constexpr float DELTA_TIME = 0.125f;

    _events.clear( );

    auto optional = _model.getPlayer( );
    if ( !optional.has_value( )) return;
    auto* player = optional.value( );
    float totalTime = player->endTime( ) - player->startTime( );

    size_t i = 0;
    auto colors = _model.defaultColorPalette.colors( );
    for ( const auto& name: manager->eventNames( ))
    {
      auto activity = manager->eventActivity( name , DELTA_TIME , totalTime );
      _events.emplace_back( name , colorQtToRush( colors[ i++ ] ) , activity );
    }
  }

  std::vector< bool >
  EventContainerComponent::getActiveEventsAt( float time ) const
  {

    std::vector< bool > result( _events.size( ) , false );

    auto optional = _model.getPlayer( );
    if ( !optional.has_value( )) return result;
    auto player = optional.value( );

    float totalTime = player->endTime( ) - player->startTime( );
    float perc = time / totalTime;

    unsigned int counter = 0;
    for ( auto event: _events )
    {
      float index = perc * static_cast<float>(event.activity.size( ));
      result[ counter ] = event.activity[ static_cast<size_t>(index) ];
      ++counter;
    }

    return result;
  }

  void EventContainerComponent::onPreDraw( )
  {
    if ( _events.empty( ) || !_model.shouldShowEventActivity( )) return;

    auto optional = _model.getPlayer( );
    if ( !optional.has_value( )) return;
    auto player = optional.value( );

    auto active = getActiveEventsAt( player->currentTime( ));

    ImGui::Begin( "Events" );

    size_t i = 0;
    for ( const auto& event: _events )
    {
      auto c = event.color;
      ImVec4 color( c.x( ) , c.y( ) , c.z( ) , c.w( ));

      ImVec4 textColor = active[ i++ ]
                         ? ImVec4{ 1.0f , 1.0f , 1.0f , 1.0f }
                         : ImVec4{ 0.5 , 0.5 , 0.5 , 1.0f };

      ImGui::ColorButton( event.name.c_str( ) , color );
      ImGui::SameLine( );
      ImGui::TextColored( textColor , "%s" , event.name.c_str( ));
    }

    ImGui::End( );
  }

}