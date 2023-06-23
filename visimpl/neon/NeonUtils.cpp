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
#include <util/DeferredUtils.h>

#include <visimpl/neon/component/GlobalUpdaterComponent.h>
#include <visimpl/neon/component/ParticleClusterComponent.h>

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


    std::vector< neon::FrameBufferTextureCreateInfo > infos{
      neon::TextureFormat::R32FG32FB32FA32F ,
      neon::TextureFormat::R8 ,
    };

    auto accumulationFrameBuffer = std::make_shared< neon::SimpleFrameBuffer >(
      app , infos , false );
    accumulationFrameBuffer->setClearColor( 0 , glm::vec4( 0.0f ));
    accumulationFrameBuffer->setClearColor( 1 , glm::vec4( 1.0f ));

    render->addRenderPass( std::make_shared< neon::DefaultRenderPassStrategy >(
      accumulationFrameBuffer ));


    auto swapFrameBuffer = std::make_shared< neon::QTSwapChainFrameBuffer >(
      app );

    render->addRenderPass(
      std::make_shared< neon::DefaultRenderPassStrategy >( swapFrameBuffer ));

    auto room = std::make_shared< neon::Room >( app );
    app->setRoom( room );


    auto material = createParticleMaterial( app , accumulationFrameBuffer );
    auto screenMaterial = createScreenMaterial(
      app ,
      swapFrameBuffer ,
      accumulationFrameBuffer->getTextures( )[ 0 ] ,
      accumulationFrameBuffer->getTextures( )[ 1 ]
    );
    auto screenModel = createScreenModel( app , screenMaterial );

    app->getAssets( ).store( material , neon::AssetStorageMode::PERMANENT );
    app->getAssets( ).store( screenMaterial ,
                             neon::AssetStorageMode::PERMANENT );
    app->getAssets( ).store( screenModel , neon::AssetStorageMode::PERMANENT );

    initGameObjects( room.get( ));

    return room;
  }


  std::shared_ptr< neon::Material >
  createParticleMaterial( neon::Application* app ,
                          std::shared_ptr< neon::FrameBuffer > frameBuffer )
  {

    std::vector< neon::ShaderUniformBinding > bindings = {
      { neon::UniformBindingType::BUFFER , sizeof( int ) } ,
    };

    auto descriptor = std::make_shared< neon::ShaderUniformDescriptor >(
      app , "particle" , bindings );

    auto shader = createShader( app , "particle" ,
                                "particle.vert" , "particle.frag" );

    neon::MaterialCreateInfo info( std::move( frameBuffer ) , shader );
    info.descriptions.vertex = ParticleVertexData::getDescription( );
    info.descriptions.instance = ParticleInstanceData::getDescription( );
    info.descriptions.uniform = descriptor;

    neon::MaterialAttachmentBlending addBlending;
    addBlending.blend = true;
    addBlending.colorSourceBlendFactor = neon::BlendFactor::ONE;
    addBlending.colorDestinyBlendFactor = neon::BlendFactor::ONE;

    neon::MaterialAttachmentBlending revealBlending;
    revealBlending.blend = true;
    revealBlending.colorSourceBlendFactor = neon::BlendFactor::ZERO;
    revealBlending.colorDestinyBlendFactor = neon::BlendFactor::ONE_MINUS_SRC_COLOR;

    info.blending.attachmentsBlending.push_back( addBlending );
    info.blending.attachmentsBlending.push_back( revealBlending );

    auto m = std::make_shared< neon::Material >( app , "particle" , info );
    m->getUniformBuffer( )->uploadData( 0 , 0 );
    return m;
  }

  std::shared_ptr< neon::Material >
  createScreenMaterial( neon::Application* app ,
                        std::shared_ptr< neon::FrameBuffer > frameBuffer ,
                        const std::shared_ptr< neon::Texture >& accumulation ,
                        const std::shared_ptr< neon::Texture >& reveal )
  {
    auto shader = createShader( app , "screen" ,
                                "screen.vert" , "screen.frag" );

    std::vector< neon::ShaderUniformBinding > bindings{
      neon::ShaderUniformBinding::image( ) ,
      neon::ShaderUniformBinding::image( )
    };

    auto descriptor = std::make_shared< neon::ShaderUniformDescriptor >(
      app , "screen" , bindings );

    neon::MaterialCreateInfo info( std::move( frameBuffer ) , shader );
    info.descriptions.vertex = neon::deferred_utils::DeferredVertex::getDescription( );
    info.descriptions.uniform = descriptor;

    neon::MaterialAttachmentBlending blending;
    blending.blend = true;
    blending.alphaSourceBlendFactor = neon::BlendFactor::ZERO;
    blending.alphaDestinyBlendFactor = neon::BlendFactor::ONE;

    info.blending.attachmentsBlending.push_back( blending );

    auto material = std::make_shared< neon::Material >( app , "screen" , info );
    material->getUniformBuffer( )->setTexture( 0 , accumulation );
    material->getUniformBuffer( )->setTexture( 1 , reveal );
    return material;
  }

  std::unique_ptr< neon::Model >
  createParticleModel( neon::Application* app ,
                       const std::shared_ptr< neon::Material >& material )
  {
    constexpr uint32_t MAX_INSTANCES = 1000000;

    std::vector< float > vertices = {
      -0.5f , -0.5f , 0.0f ,
      0.5f , -0.5f , 0.0f ,
      -0.5f , 0.5f , 0.0f ,
      0.5f , 0.5f , 0.0f };
    std::vector< uint32_t > indices = { 0 , 1 , 2 , 1 , 3 , 2 };

    auto mesh = std::make_shared< neon::Mesh >( app , "particle" , material );
    mesh->setMeshData( vertices , indices );

    std::vector< std::shared_ptr< neon::Mesh>> meshes{ mesh };
    auto model = std::make_unique< neon::Model >( app , "particle" , meshes ,
                                                  MAX_INSTANCES );
    model->defineInstanceStruct< ParticleInstanceData >( );
    return model;
  }

  std::shared_ptr< neon::Model >
  createScreenModel( neon::Application* app ,
                     const std::shared_ptr< neon::Material >& material )
  {
    auto model = neon::deferred_utils::createScreenModel( app , "screen" );
    model->addMaterial( material );
    return model;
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
      sizeof( ParticleInstanceData ) ,
      neon::InputRate::INSTANCE
    );
    description.addAttribute( 3 , 0 );

    return description;
  }

  void initGameObjects( neon::Room* room )
  {
    room->getCamera( ).lookAt( glm::vec3( 0 , 0 , 1 ));

    auto updaterGO = room->newGameObject( );
    updaterGO->setName( "Updater" );
    updaterGO->newComponent< GlobalUpdaterComponent >( );

    auto movementGO = room->newGameObject( );
    movementGO->setName( "Movement" );
    movementGO->newComponent< neon::CameraMovementComponent >( );

    auto material = room->getApplication( )->getAssets( ).get< neon::Material >(
      "particle" );

    if ( material.has_value( ))
    {
      auto clusterGO = room->newGameObject( );
      clusterGO->setName( "Cluster" );
      auto cluster = clusterGO->newComponent< ParticleClusterComponent >(
        room->getApplication( ) , material.value( ));

      GIDUSet ids;
      tGidPosMap positions;

      constexpr uint32_t AMOUNT = 10000;
      uint32_t cubic = std::cbrt( AMOUNT );
      for ( uint32_t i = 0; i < AMOUNT; i++ )
      {
        uint32_t x = i % cubic;
        uint32_t z = ( i / cubic ) % cubic;
        uint32_t y = ( i / cubic ) / cubic;

        ids.insert( i );
        vec3 pos{ x , y , z };
        positions.insert( std::make_pair( i , pos ));
      }

      cluster->setParticleData( ids , positions );
    }

    auto screenModel = room->getApplication( )->getAssets( ).get< neon::Model >(
      "screen" );
    if ( screenModel.has_value( ))
    {
      auto testGO = room->newGameObject( );
      testGO->setName( "Screen Model" );
      testGO->newComponent< neon::GraphicComponent >( screenModel.value( ));
    }
  }
}