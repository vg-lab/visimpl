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
// Created by gaelr on 11/10/23.
//

#include "StackLayout.h"

StackLayout::StackLayout( )
  : QLayout( )
{ }

StackLayout::StackLayout( QWidget* parent )
  : QLayout( parent )
{ }

StackLayout::~StackLayout( )
{
  for ( auto& item: _items )
  {
    delete item;
  }
}

void StackLayout::addItem( QLayoutItem* item )
{
  _items.append( item );
}

QSize StackLayout::sizeHint( ) const
{
  return QSize( 1 , 1 );
}

QSize StackLayout::minimumSize( ) const
{
  return QSize( 1 , 1 );
}

int StackLayout::count( ) const
{
  return _items.size( );
}

QLayoutItem* StackLayout::itemAt( int index ) const
{
  return _items.value( index );
}

QLayoutItem* StackLayout::takeAt( int index )
{
  return index >= 0 && index < count( ) ? _items.takeAt( 0 ) : nullptr;
}

void StackLayout::setGeometry( const QRect& rect )
{
  QLayout::setGeometry( rect );

  for ( const auto& item: _items )
  {
    item->setGeometry( rect );
  }
}
