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
// Created by gaelr on 14/06/23.
//

#include "GlobalUpdaterComponent.h"

#include <visimpl/neon/component/PlayerComponent.h>
#include <visimpl/ViSimplModel.h>

namespace visimpl
{

  GlobalUpdaterComponent::GlobalUpdaterComponent(
    const ViSimplModel& viSimpl ,
    neon::IdentifiableWrapper< PlayerComponent > player )
    : _time( 0.0f )
    , _decay( 1.0f )
    , _solidMode( false )
    , _accumulativeMode( false )
    , _viSimpl( viSimpl )
    , _player( player )
  {
  }

  void GlobalUpdaterComponent::onPreDraw( )
  {
    auto& camera = getRoom( )->getCamera( );

    camera.setFrustum( camera.getFrustum( ).withAspectRatio(
      getApplication( )->getAspectRatio( )));

    getApplication( )->getRender( )->getGlobalUniformBuffer( ).uploadData(
      0 ,
      GlobalData{
        camera.getView( ) ,
        camera.getFrustum( ).getProjection( ) ,
        camera.getViewProjection( ) ,
        _viSimpl.planes.getLeftClippingPlane( ) ,
        _viSimpl.planes.getRightClippingPlane( ) ,
        _time + _player->getElapsedTimeAfterUpdate( ) ,
        _decay ,
        _solidMode ? 1 : 0 ,
        _accumulativeMode ? 1 : 0 ,
        _viSimpl.planes.isEnabled( ) ? 1 : 0,
        _viSimpl.planes.isShowPlanes( ) ? 1 : 0
      } );
  }

  float GlobalUpdaterComponent::getTime( ) const
  {
    return _time;
  }

  void GlobalUpdaterComponent::setTime( float time )
  {
    _time = time;
  }

  float GlobalUpdaterComponent::getDecay( ) const
  {
    return _decay;
  }

  void GlobalUpdaterComponent::setDecay( float decay )
  {
    _decay = decay;
  }

  bool GlobalUpdaterComponent::isSolidMode( ) const
  {
    return _solidMode;
  }

  void GlobalUpdaterComponent::setSolidMode( bool solidMode )
  {
    _solidMode = solidMode;
  }

  bool GlobalUpdaterComponent::isAccumulativeMode( ) const
  {
    return _accumulativeMode;
  }

  void GlobalUpdaterComponent::setAccumulativeMode( bool accumulativeMode )
  {
    _accumulativeMode = accumulativeMode;
  }

}
