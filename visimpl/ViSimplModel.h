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
// Created by gaelr on 10/10/23.
//

#ifndef VISIMPL_VISIMPLMODEL_H
#define VISIMPL_VISIMPLMODEL_H

#include <optional>

#include <rush/rush.h>

#include <simil/SpikesPlayer.h>
#include <scoop/ColorPalette.h>

#include <sumrice/Property.h>

#include <visimpl/ParticleSystem.h>
#include <visimpl/PlaneSystem.h>

namespace visimpl
{

  class EventContainer;

  struct ViSimplModel
  {
    Property backgroundColor;
    Property clippingPlanesColor;

    Property showFPS;
    Property showCurrentTime;
    Property showEventActivity;

    Property player;

    EventContainer* eventContainer;
    scoop::ColorPalette defaultColorPalette;

    ParticleSystem particles;
    PlaneSystem planes;

    explicit ViSimplModel( QObject* parent = nullptr )
      : backgroundColor( rush::Vec4f{ 0.0f , 0.0f , 0.0f , 1.0f } , parent )
      , clippingPlanesColor( rush::Vec4f{ 1.0f , 1.0f , 1.0f , 1.0f } , parent )
      , showFPS( false , parent )
      , showCurrentTime( false , parent )
      , showEventActivity( false , parent )
      , player( std::optional< simil::SpikesPlayer* >( ) , parent )
      , defaultColorPalette( scoop::ColorPalette::colorBrewerQualitative(
        scoop::ColorPalette::ColorBrewerQualitative::Set1 , 9 ))
      , particles( )
      , planes( )
    {
    }

    rush::Vec4f getBackgroundColor( ) const;

    rush::Vec4f getClippingPlanesColor( ) const;

    bool shouldShowFPS( ) const;

    bool shouldShowCurrentTime( ) const;

    bool shouldShowEventActivity( ) const;

    std::optional< simil::SpikesPlayer* > getPlayer( ) const;

    void assignPlayer( simil::SpikesPlayer* p );

  };

}


#endif //VISIMPL_VISIMPLMODEL_H
