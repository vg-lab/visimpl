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

#ifndef VISIMPL_CAMERACONTROLLERCOMPONENT_H
#define VISIMPL_CAMERACONTROLLERCOMPONENT_H

#include <engine/Engine.h>
#include <visimpl/types.h>

namespace visimpl
{

  class CameraControllerComponent : public neon::Component
  {

    struct Position
    {
      rush::Vec3f position;
      rush::Vec2f rotation;
      float radius;
    };

    Position _position;
    Position _home;

    rush::Vec3f _velocity;
    rush::Vec2f _angularVelocity;
    float _radiusVelocity;
    bool _draggingPosition;
    bool _draggingRotation;

    void refreshCamera( );

    void dragRotation( const neon::CursorMoveEvent& event );

    void dragPosition( const neon::CursorMoveEvent& event );

  public:

    CameraControllerComponent( );

    void onStart( ) override;

    void onUpdate( float deltaTime ) override;

    void onCursorMove( const neon::CursorMoveEvent& event ) override;

    void onMouseButton( const neon::MouseButtonEvent& event ) override;

    void onScroll( const neon::ScrollEvent& event ) override;

    const Position& getPosition( ) const;

    void setPosition( const Position& position );

    const Position& getHome( ) const;

    void setHome( const Position& home );

    void focusOnBoundingBox( const tBoundingBox& bb );

    void markCurrentAsHome( );

    void goToHome( );

  };

  REGISTER_COMPONENT( CameraControllerComponent , "Camera Controller" );
}

#endif //VISIMPL_CAMERACONTROLLERCOMPONENT_H
