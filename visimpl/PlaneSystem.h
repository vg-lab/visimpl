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

#ifndef VISIMPL_PLANESYSTEM_H
#define VISIMPL_PLANESYSTEM_H

#include <QObject>

#include <rush/rush.h>

namespace visimpl
{

  class PlaneSystem : public QObject
  {

  Q_OBJECT

    bool _enabled;
    bool _showPlanes;

    rush::Vec3f _center;
    float _distance;
    float _height;
    float _width;
    rush::Quatf _rotation;

    mutable bool _dirty;
    mutable size_t _dirtyCounter;

    mutable rush::Vec4f _leftClippingPlane;
    mutable rush::Vec4f _rightClippingPlane;
    mutable std::array< rush::Vec3f , 4 > _leftRenderPlane;
    mutable std::array< rush::Vec3f , 4 > _rightRenderPlane;

    void generatePlanes( ) const;

  public:

    PlaneSystem( );

    bool isEnabled( ) const;

    void setEnabled( bool enabled );

    bool isShowPlanes( ) const;

    void setShowPlanes( bool showPlanes );

    const rush::Vec3f& getCenter( ) const;

    void setCenter( const rush::Vec3f& center );

    float getDistance( ) const;

    void setDistance( float distance );

    float getHeight( ) const;

    void setHeight( float height );

    float getWidth( ) const;

    void setWidth( float width );

    const rush::Quatf& getRotation( ) const;

    void setRotation( const rush::Quatf& rotation );

    void setFromBoundingBox( const rush::Vec3f& min , const rush::Vec3f& max );

    size_t getDirtyCounter( ) const;

    const rush::Vec4f& getLeftClippingPlane( ) const;

    const rush::Vec4f& getRightClippingPlane( ) const;

    const std::array< rush::Vec3f , 4 >& getLeftRenderPlane( ) const;

    const std::array< rush::Vec3f , 4 >& getRightRenderPlane( ) const;

  };

}

#endif //VISIMPL_PLANESYSTEM_H
