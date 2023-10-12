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

#ifndef VISIMPL_PROPERTY_H
#define VISIMPL_PROPERTY_H

#include <QObject>
#include <any>
#include <typeindex>

class Property : public QObject
{
Q_OBJECT

  std::type_index _type;
  std::any _value;

public:

  Property( const std::any& initial , QObject* parent = nullptr )
    : QObject( parent )
    , _type( initial.type( ))
    , _value( initial )
  {
  }

  const std::any& getValue( ) const
  {
    return _value;
  }

  // Implicit conversions

  Property& operator=( const std::any& other )
  {
    setValue( other );
    return *this;
  }

  template< typename T >
  T as( ) const
  {
    return std::any_cast< T >( _value );
  }

public slots:

  void setValue( const std::any& value )
  {
    if ( value.type( ) != _type )
    {
      std::cerr << "Invalid property type: " << value.type( ).name( )
                << " !=" << _type.name( ) << std::endl;
      return;
    }
    _value = value;
    emit valueChanged( *this );
  };

signals:

  void valueChanged( const Property& value );

};

#endif //VISIMPL_PROPERTY_H
