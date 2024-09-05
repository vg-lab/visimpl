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

#include "PlaneSystemComponent.h"

#include <visimpl/ViSimplModel.h>

namespace visimpl
{
  PlaneSystemComponent::PlaneSystemComponent(
    const ViSimplModel& viSimpl ,
    const std::shared_ptr < neon::Model >& model )
    : _viSimpl( viSimpl )
      , _model( model )
  {
  }

  PlaneSystemComponent::~PlaneSystemComponent( )
  {
    _model->freeInstance( *_left );
    _model->freeInstance( *_right );
    getRoom( )->unmarkUsingModel( _model.get( ) );
  }

  void PlaneSystemComponent::onStart( )
  {
    getRoom( )->markUsingModel( _model.get( ) );
    auto left = _model->createInstance( );
    if ( !left.isOk( ) )
    {
      std::cerr << left.getError( ) << std::endl;
      return;
    }
    _left = left.getResult( );

    auto right = _model->createInstance( );
    if ( !right.isOk( ) )
    {
      std::cerr << right.getError( ) << std::endl;
      return;
    }
    _right = right.getResult( );
  }

  void PlaneSystemComponent::onPreDraw( )
  {
    auto& planes = _viSimpl.planes;
    if ( _dirtyCounter == planes.getDirtyCounter( ) ) return;
    _dirtyCounter = planes.getDirtyCounter( );

    _model->uploadDataRaw( *_left , 0 , planes.getLeftRenderPlane( ).data( ) );
    _model->uploadDataRaw( *_right , 0 ,
                           planes.getRightRenderPlane( ).data( ) );
  }
}
