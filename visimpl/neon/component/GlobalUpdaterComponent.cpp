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

namespace visimpl
{

  GlobalUpdaterComponent::GlobalUpdaterComponent( )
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
        camera.getViewProjection( )
      } );


    //std::cout << camera.getPosition( ).x << ", " << camera.getPosition( ).y
    //          << ", " << camera.getPosition( ).z << std::endl;
  }

}
