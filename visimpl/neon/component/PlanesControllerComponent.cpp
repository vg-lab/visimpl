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
// Created by gaelr on 5/07/23.
//

#include "PlanesControllerComponent.h"

#include <visimpl/ViSimplModel.h>

namespace visimpl
{

  void PlanesControllerComponent::refreshCamera( )
  {
    auto& planes = _model.planes;

    planes.setRotation(
      rush::Quatf::angleAxis( _rotation.y( ) , { 0.0f , 1.0f , 0.0f } ) *
      rush::Quatf::angleAxis( _rotation.x( ) , { 0.0f , 0.0f , 1.0f } )
    );

  }

  PlanesControllerComponent::PlanesControllerComponent(
    ViSimplModel& model )
    : _model( model )
    , _rotation( 0.0f )
    , _angularVelocity( 0.0f )
    , _dragging( false )
  {
  }

  void PlanesControllerComponent::onStart( )
  {
    refreshCamera( );
  }

  void PlanesControllerComponent::onUpdate( float deltaTime )
  {

    if ( _dragging )
    {
      _angularVelocity = rush::Vec2f( 0.0f ,
                                      0.0f ); // Reset when not moving.
      return;
    }
    bool refresh = false;


    if ( std::abs( _angularVelocity.x( )) > 0.01f ||
         std::abs( _angularVelocity.y( )) > 0.01f )
    {
      // Damping force
      constexpr float D = 10.0f;
      auto force = -D * _angularVelocity;

      // Symplectic Euler integration!
      _angularVelocity += force * deltaTime;
      _rotation += _angularVelocity * deltaTime;
      _rotation.x( ) = std::clamp( _rotation.x( ) ,
                                   -( float ) M_PI_2 + 0.0001f ,
                                   ( float ) M_PI_2 - 0.0001f );
      refresh = true;
    }

    if ( refresh )
    {
      refreshCamera( );
    }
  }

  void PlanesControllerComponent::onCursorMove(
    const neon::CursorMoveEvent& event )
  {
    constexpr float SCALE = -0.01f;
    if ( !_dragging ) return;

    rush::Vec2f delta = { static_cast<float>(event.delta.y( ) * SCALE) ,
                          static_cast<float>(event.delta.x( ) * SCALE) };

    _rotation += delta;
    _rotation.x( ) = std::clamp( _rotation.x( ) , -( float ) M_PI_2 + 0.0001f ,
                                 ( float ) M_PI_2 - 0.0001f );

    _angularVelocity = delta / getApplication( )
      ->getCurrentFrameInformation( ).currentDeltaTime;
    refreshCamera( );
  }

  void PlanesControllerComponent::onMouseButton(
    const neon::MouseButtonEvent& event )
  {
    if ( event.button == neon::MouseButton::BUTTON_PRIMARY )
    {
      _dragging = event.action == neon::KeyboardAction::PRESS
                  && event.isModifierActive( neon::KeyboardModifier::SHIFT )
                  && _model.planes.isEnabled( );
    }
  }
}
