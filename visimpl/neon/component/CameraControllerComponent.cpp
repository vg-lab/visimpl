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

#include "CameraControllerComponent.h"

namespace visimpl
{

  void CameraControllerComponent::refreshCamera( )
  {
    auto& camera = getGameObject( )->getRoom( )->getCamera( );

    camera.setRotation(
      rush::Quatf::angleAxis( _rotation.y( ) , { 0.0f , 1.0f , 0.0f } ) *
      rush::Quatf::angleAxis( _rotation.x( ) , { 1.0f , 0.0f , 0.0f } ));

    auto direction = -camera.getForward( );
    camera.setPosition( _position + direction * _radius );
  }

  CameraControllerComponent::CameraControllerComponent( )
    : _position( 0.0f )
    , _velocity( 0.0f )
    , _rotation( 0.0f )
    , _angularVelocity( 0.0f )
    , _radius( 2500 )
    , _radiusVelocity( 0.0f )
    , _draggingPosition( false )
    , _draggingRotation( false )
  {
  }

  void CameraControllerComponent::onStart( )
  {
    refreshCamera( );
  }

  void CameraControllerComponent::onUpdate( float deltaTime )
  {

    if ( _draggingRotation )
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

    if ( std::abs( _radiusVelocity ) > 0.001f )
    {
      // Damping force
      constexpr float D = 10.0f;
      auto force = -D * _radiusVelocity;

      // Symplectic Euler integration!
      _radiusVelocity += force * deltaTime;
      _radius += _radiusVelocity * deltaTime;
      if ( _radius < 10.0f )
      {
        _radius = 10.0f;
        _radiusVelocity = 0.0f;
      }

      refresh = true;
    }


    if ( std::abs( _velocity.x( )) > 0.01f ||
         std::abs( _velocity.y( )) > 0.01f ||
         std::abs( _velocity.z( )) > 0.01f )
    {
      // Damping force
      constexpr float D = 10.0f;
      auto force = -D * _velocity;

      // Symplectic Euler integration!
      _velocity += force * deltaTime;
      _position += _velocity * deltaTime;
      refresh = true;
    }


    if ( refresh )
    {
      refreshCamera( );
    }
  }

  void CameraControllerComponent::onCursorMove(
    const neon::CursorMoveEvent& event )
  {
    if ( _draggingRotation ) dragRotation( event );
    if ( _draggingPosition ) dragPosition( event );
  }

  void CameraControllerComponent::onMouseButton(
    const neon::MouseButtonEvent& event )
  {
    if ( event.button == neon::MouseButton::BUTTON_PRIMARY )
    {
      bool shift = event.isModifierActive( neon::KeyboardModifier::SHIFT );
      bool control = event.isModifierActive( neon::KeyboardModifier::CONTROL );
      bool active = event.action == neon::KeyboardAction::PRESS && !shift;

      _draggingPosition = active && control;
      _draggingRotation = active && !control;
    }
  }

  void CameraControllerComponent::onScroll( const neon::ScrollEvent& event )
  {
    constexpr float SCALE = 1000.0f;
    _radiusVelocity -= event.delta.y( ) * SCALE;
  }

  void
  CameraControllerComponent::dragRotation( const neon::CursorMoveEvent& event )
  {
    constexpr float SCALE = -0.01f;

    rush::Vec2f delta = { static_cast<float>(event.delta.y( ) * SCALE) ,
                          static_cast<float>(event.delta.x( ) * SCALE) };

    _rotation += delta;
    _rotation.x( ) = std::clamp( _rotation.x( ) , -( float ) M_PI_2 + 0.0001f ,
                                 ( float ) M_PI_2 - 0.0001f );

    _angularVelocity = delta / getApplication( )
      ->getCurrentFrameInformation( ).currentDeltaTime;
    refreshCamera( );
  }

  void
  CameraControllerComponent::dragPosition( const neon::CursorMoveEvent& event )
  {
    constexpr float SCALE = 1.0f;

    rush::Vec3f delta = { static_cast<float>(-event.delta.x( ) * SCALE) ,
                          static_cast<float>(event.delta.y( ) * SCALE) ,
                          0.0f };

    delta = getGameObject( )->getRoom( )->getCamera( ).getRotation( ) * delta;

    _position += delta;
    _velocity = delta / getApplication( )
      ->getCurrentFrameInformation( ).currentDeltaTime;

    refreshCamera( );
  }
}
