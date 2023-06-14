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
// Created by gaelr on 13/06/23.
//

#include "NeonUtils.h"

#include <utility>

#include <util/component/CameraMovementComponent.h>

#include "GlobalUpdaterComponent.h"

CMRC_DECLARE( shaders );

namespace visimpl
{

  std::shared_ptr< neon::ShaderProgram >
  createShader( neon::Application* application ,
                const std::string& name ,
                const std::string& vert ,
                const std::string& frag )
  {
    auto defaultVert = cmrc::shaders::get_filesystem( ).open( vert );
    auto defaultFrag = cmrc::shaders::get_filesystem( ).open( frag );

    auto result = neon::ShaderProgram::createShader(
      application , name , defaultVert , defaultFrag );
    if ( !result.isOk( ))
    {
      std::cerr << result.getError( ) << std::endl;
      throw std::runtime_error( result.getError( ));
    }

    return result.getResult( );
  }

  std::shared_ptr< neon::Room > initVisimplRender( neon::Application* app )
  {
    std::vector< neon::ShaderUniformBinding > globalBindings = {
      { neon::UniformBindingType::BUFFER ,
        sizeof( GlobalUpdaterComponent::GlobalData ) } ,
    };

    auto globalDescriptor = std::make_shared< neon::ShaderUniformDescriptor >(
      app , "default" , globalBindings );

    auto render = std::make_shared< neon::Render >(
      app , "render" , globalDescriptor );
    app->setRender( render );

    auto swapFrameBuffer = std::make_shared< neon::QTSwapChainFrameBuffer >(
      app );

    render->addRenderPass(
      std::make_shared< neon::DefaultRenderPassStrategy >( swapFrameBuffer ));

    auto room = std::make_shared< neon::Room >( app );
    app->setRoom( room );


    auto material = createParticleMaterial( app , swapFrameBuffer );
    auto model = createParticleModel( app , material );

    app->getAssets( ).store( material , neon::AssetStorageMode::PERMANENT );
    app->getAssets( ).store( model , neon::AssetStorageMode::PERMANENT );

    initGameObjects( room.get( ));

    return room;
  }


  std::shared_ptr< neon::Material >
  createParticleMaterial( neon::Application* app ,
                          std::shared_ptr< neon::FrameBuffer > frameBuffer )
  {

    auto shader = createShader( app , "particle" ,
                                "particle.vert" , "particle.frag" );

    neon::MaterialCreateInfo info( std::move( frameBuffer ) , shader );
    info.descriptions.vertex = ParticleVertexData::getDescription( );
    info.descriptions.instance = ParticleInstanceData::getDescription( );

    return std::make_shared< neon::Material >( app , "particle" , info );
  }

  std::shared_ptr< neon::Model >
  createParticleModel( neon::Application* app ,
                       const std::shared_ptr< neon::Material >& material )
  {
    constexpr uint32_t MAX_INSTANCES = 2000000;

    std::vector< float > vertices = {
      -0.5f , -0.5f , 0.0f ,
      0.5f , -0.5f , 0.0f ,
      -0.5f , 0.5f , 0.0f ,
      0.5f , 0.5f , 0.0f };
    std::vector< uint32_t > indices = { 0 , 1 , 2 , 1 , 3 , 2 };

    auto mesh = std::make_shared< neon::Mesh >( app , "particle" , material );
    mesh->setMeshData( vertices , indices );

    std::vector< std::shared_ptr< neon::Mesh>> meshes{ mesh };
    return std::make_shared< neon::Model >( app , "particle" , meshes ,
                                            MAX_INSTANCES );
  }

  neon::InputDescription ParticleVertexData::getDescription( )
  {
    neon::InputDescription description(
      sizeof( ParticleVertexData ) ,
      neon::InputRate::VERTEX
    );
    description.addAttribute( 3 , 0 );

    return description;
  }

  neon::InputDescription ParticleInstanceData::getDescription( )
  {
    neon::InputDescription description(
      sizeof( ParticleVertexData ) ,
      neon::InputRate::INSTANCE
    );
    description.addAttribute( 3 , 0 );

    return description;
  }

  void initGameObjects( neon::Room* room )
  {
    auto updaterGO = room->newGameObject( );
    updaterGO->setName( "Updater" );
    updaterGO->newComponent< GlobalUpdaterComponent >( );

    auto movementGO = room->newGameObject( );
    movementGO->setName( "Movement" );
    movementGO->newComponent< neon::CameraMovementComponent >( );

    auto model = room->getApplication( )->getAssets( ).get< neon::Model >(
      "particle" );

    if ( model.has_value( ))
    {
      auto testGO = room->newGameObject( );
      testGO->setName( "Test" );
      testGO->newComponent< neon::GraphicComponent >( model.value( ));
    }
  }
}