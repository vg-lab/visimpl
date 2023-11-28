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
// Created by gaeqs on 31/10/23.
//

#include "PlaneSystem.h"

namespace visimpl
{

  PlaneSystem::PlaneSystem( )
    : _enabled( false )
    , _showPlanes( true )
    , _distance( 0.0f )
    , _height( 0.0f )
    , _width( 0.0f )
    , _rotation( )
    , _dirty( true )
    , _dirtyCounter( 1 )
    , _leftClippingPlane( )
    , _rightClippingPlane( )
    , _leftRenderPlane( )
    , _rightRenderPlane( )
  {

  }

  bool PlaneSystem::isEnabled( ) const
  {
    return _enabled;
  }

  void PlaneSystem::setEnabled( bool enabled )
  {
    _enabled = enabled;
  }

  const rush::Vec3f& PlaneSystem::getCenter( ) const
  {
    return _center;
  }

  void PlaneSystem::setCenter( const rush::Vec3f& center )
  {
    _center = center;
    _dirty = true;
    _dirtyCounter++;
  }

  float PlaneSystem::getDistance( ) const
  {
    return _distance;
  }

  void PlaneSystem::setDistance( float distance )
  {
    _distance = distance;
    _dirty = true;
    _dirtyCounter++;
  }

  float PlaneSystem::getHeight( ) const
  {
    return _height;
  }

  void PlaneSystem::setHeight( float height )
  {
    _height = height;
    _dirty = true;
    _dirtyCounter++;
  }

  float PlaneSystem::getWidth( ) const
  {
    return _width;
  }

  void PlaneSystem::setWidth( float width )
  {
    _width = width;
    _dirty = true;
    _dirtyCounter++;
  }

  const rush::Quatf& PlaneSystem::getRotation( ) const
  {
    return _rotation;
  }

  void PlaneSystem::setRotation( const rush::Quatf& rotation )
  {
    _rotation = rotation;
    _dirty = true;
    _dirtyCounter++;
  }

  void PlaneSystem::setFromBoundingBox( const rush::Vec3f& min ,
                                        const rush::Vec3f& max )
  {
    _center = ( min + max ) * 0.5f;
    _distance = std::abs( max.x( ) - min.x( )) + 1.0f;
    _height = std::abs( max.y( ) - min.y( ));
    _width = std::abs( max.z( ) - min.z( ));
    _rotation = { };
    _dirty = true;
    _dirtyCounter++;
  }

  const rush::Vec4f&
  PlaneSystem::getLeftClippingPlane( ) const
  {
    if ( _dirty ) generatePlanes( );
    return _leftClippingPlane;
  }

  const rush::Vec4f&
  PlaneSystem::getRightClippingPlane( ) const
  {
    if ( _dirty ) generatePlanes( );
    return _rightClippingPlane;
  }

  const std::array< rush::Vec3f , 4 >& PlaneSystem::getLeftRenderPlane( ) const
  {
    if ( _dirty ) generatePlanes( );
    return _leftRenderPlane;
  }

  const std::array< rush::Vec3f , 4 >& PlaneSystem::getRightRenderPlane( ) const
  {
    if ( _dirty ) generatePlanes( );
    return _rightRenderPlane;
  }

  void PlaneSystem::generatePlanes( ) const
  {
    rush::Vec3f offset = rush::Vec3f( _distance , _height , _width ) * 0.5f;
    rush::Vec3f leftCenter = _center;
    rush::Vec3f rightCenter = _center;
    leftCenter.x( ) -= offset.x( );
    rightCenter.x( ) += offset.x( );

    // Generate local points
    _leftRenderPlane.fill( leftCenter );
    _rightRenderPlane.fill( rightCenter );

    auto set = [ offset ]( auto& array )
    {
      array[ 0 ] += rush::Vec3f( 0.0f , +offset.y( ) , -offset.z( ));
      array[ 1 ] += rush::Vec3f( 0.0f , -offset.y( ) , -offset.z( ));
      array[ 2 ] += rush::Vec3f( 0.0f , -offset.y( ) , +offset.z( ));
      array[ 3 ] += rush::Vec3f( 0.0f , +offset.y( ) , +offset.z( ));
    };

    auto rotate = [ ]( auto& array , rush::Quatf rotation )
    {
      for ( auto& item: array )
      {
        item = rotation * item;
      }
    };

    set( _leftRenderPlane );
    set( _rightRenderPlane );

    rotate( _leftRenderPlane , _rotation );
    rotate( _rightRenderPlane , _rotation );

    auto rotatedCenter = _rotation * _center;
    auto rotatedLeftCenter = _rotation * leftCenter;
    auto rotatedRightCenter = _rotation * rightCenter;

    rush::Vec3f leftNormal = ( rotatedCenter - rotatedLeftCenter ).normalized( );
    rush::Vec3f rightNormal = ( rotatedCenter - rotatedRightCenter ).normalized( );

    _leftClippingPlane = { leftNormal[ 0 ] , leftNormal[ 1 ] ,
                           leftNormal[ 2 ] ,
                           -rotatedLeftCenter.dot( leftNormal ) };

    _rightClippingPlane = { rightNormal[ 0 ] , rightNormal[ 1 ] ,
                            rightNormal[ 2 ] ,
                            -rotatedRightCenter.dot( rightNormal ) };
  }

  size_t PlaneSystem::getDirtyCounter( ) const
  {
    return _dirtyCounter;
  }

  bool PlaneSystem::isShowPlanes( ) const
  {
    return _showPlanes;
  }

  void PlaneSystem::setShowPlanes( bool showPlanes )
  {
    _showPlanes = showPlanes;
  }
}
