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
// Created by gaeqs on 20/10/23.
//

#include "CameraPosition.h"

#include <ranges>
#include <string_view>

namespace
{
  struct StreamDotSeparator : std::numpunct< char >
  {
    char do_decimal_point( ) const
    { return '.'; }
  };

}

namespace visimpl
{

  CameraPosition::CameraPosition( const neon::Camera& camera )
  {
    position = camera.getPosition( );
    rotation = camera.getRotation( );
  }

  CameraPosition::CameraPosition( const std::string& data )
  {
    auto split = data | std::ranges::views::split( ';' )
                 | std::ranges::views::transform(
      [ ]( auto&& str )
      {
        return std::string_view( &*str.begin( ) , std::ranges::distance( str ));
      } );

    float values[7] = { };

    size_t i = 0;
    for ( const auto& v: split )
    {
      std::from_chars( v.data( ) , v.end( ) , values[ i++ ] );
      if ( i >= 7 ) break;
    }

    position = { values[ 0 ] , values[ 1 ] , values[ 2 ] };
    rotation = { values[ 3 ] , values[ 4 ] , values[ 5 ] , values[ 6 ] };
  }

  void CameraPosition::apply( neon::Camera& camera ) const
  {
    camera.setPosition( position );
    camera.setRotation( rotation );
  }

  std::string CameraPosition::toString( ) const
  {
    std::stringstream stream;
    stream.imbue( std::locale( stream.getloc( ) , new StreamDotSeparator( )));

    auto& p = position;
    auto& r = rotation;

    stream << p.x( ) << ";" << p.y( ) << ";" << p.z( ) << ";"
           << r.x << ";" << r.y << ";" << r.z << ";" << r.s;
    return stream.str( );
  }

}
