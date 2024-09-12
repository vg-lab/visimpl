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

#include <neon/util/component/CameraMovementComponent.h>
#include <neon/util/component/DebugOverlayComponent.h>
#include <neon/util/DeferredUtils.h>

#include <visimpl/neon/component/GlobalUpdaterComponent.h>
#include <visimpl/neon/component/ParticleClusterComponent.h>
#include <visimpl/neon/component/CameraControllerComponent.h>
#include <visimpl/neon/component/EventContainerComponent.h>
#include <visimpl/neon/component/PlayerComponent.h>
#include <visimpl/neon/component/PlaneSystemComponent.h>
#include <visimpl/neon/component/PlanesControllerComponent.h>

#include <neon/render/buffer/QTSwapChainFrameBuffer.h>

CMRC_DECLARE(shaders);

namespace visimpl {
    std::shared_ptr<neon::ShaderProgram>
    createShader(neon::Application* application,
                 const std::string& name,
                 const std::string& vert,
                 const std::string& frag) {
        auto defaultVert = cmrc::shaders::get_filesystem().open(vert);
        auto defaultFrag = cmrc::shaders::get_filesystem().open(frag);

        auto result = neon::ShaderProgram::createShader(
            application, name, defaultVert, defaultFrag);
        if(!result.isOk()) {
            std::cerr << result.getError() << std::endl;
            throw std::runtime_error(result.getError());
        }

        return result.getResult();
    }

    NeonModel initVisimplRender(
        neon::Application* app,
        ViSimplModel& visimpl) {
        NeonModel model;

        std::vector<neon::ShaderUniformBinding> globalBindings = {
            {
                neon::UniformBindingType::BUFFER,
                sizeof(GlobalUpdaterComponent::GlobalData)
            },
        };

        auto globalDescriptor = std::make_shared<neon::ShaderUniformDescriptor>(
            app, "default", globalBindings);

        auto render = std::make_shared<neon::Render>(
            app, "render", globalDescriptor);
        app->setRender(render);


        std::vector<neon::FrameBufferTextureCreateInfo> infos{
            neon::TextureFormat::R32FG32FB32FA32F,
            neon::TextureFormat::R8,
        };

        auto accumulationFrameBuffer = std::make_shared<
            neon::SimpleFrameBuffer>(
            app, infos, false);
        accumulationFrameBuffer->setClearColor(
            0, rush::Vec4f(0.0f, 0.0f, 0.0f, 0.0f));
        accumulationFrameBuffer->setClearColor(
            1, rush::Vec4f(1.0f, 1.0f, 1.0f, 1.0f));

        render->addRenderPass(
            std::make_shared<neon::DefaultRenderPassStrategy>(
                accumulationFrameBuffer));


        auto swapFrameBuffer = std::make_shared<neon::QTSwapChainFrameBuffer>(
            app);
        model.screenFrameBuffer = swapFrameBuffer;

        render->addRenderPass(
            std::make_shared<
                neon::DefaultRenderPassStrategy>(swapFrameBuffer));

        auto room = std::make_shared<neon::Room>(app);
        app->setRoom(room);
        model.room = room;

        auto material = createParticleMaterial(app, accumulationFrameBuffer);
        auto screenMaterial = createScreenMaterial(
            app,
            swapFrameBuffer,
            accumulationFrameBuffer->getTextures()[0],
            accumulationFrameBuffer->getTextures()[1]
        );
        auto planeMaterial = createPlaneMaterial(app, swapFrameBuffer);

        auto screenModel = createScreenModel(app, screenMaterial);
        auto planeModel = createPlaneModel(app, planeMaterial);

        app->getAssets().store(material, neon::AssetStorageMode::PERMANENT);
        app->getAssets().store(screenMaterial,
                               neon::AssetStorageMode::PERMANENT);
        app->getAssets().store(planeMaterial,
                               neon::AssetStorageMode::PERMANENT);
        app->getAssets().store(screenModel,
                               neon::AssetStorageMode::PERMANENT);
        app->getAssets().store(planeModel,
                               neon::AssetStorageMode::PERMANENT);

        initGameObjects(room.get(), visimpl, model);

        model.domainManager = std::make_unique<ParticleDomainManager>(
            room.get(), material, model.globalUpdater);

        model.player->init(visimpl.getPlayer().value_or(nullptr),
                           model.domainManager.get());

        return model;
    }


    std::shared_ptr<neon::Material>
    createParticleMaterial(neon::Application* app,
                           std::shared_ptr<neon::FrameBuffer> frameBuffer) {
        std::vector<neon::ShaderUniformBinding> bindings = {};


        auto materialDescriptor = std::make_shared<
            neon::ShaderUniformDescriptor>(
            app, "particle", bindings);

        auto modelDescriptor = getParticleModelUniformDescriptor(app);


        auto shader = createShader(app, "particle",
                                   "particle.vert", "particle.frag");

        neon::MaterialCreateInfo info(std::move(frameBuffer), shader);
        info.descriptions.vertex.
                push_back(ParticleVertexData::getDescription());
        info.descriptions.instance.push_back(
            ParticleInstancePosition::getDescription());
        info.descriptions.instance.push_back(
            ParticleInstanceTimestamp::getDescription());
        info.descriptions.uniform = materialDescriptor;
        info.descriptions.extraUniforms.push_back(modelDescriptor);

        neon::MaterialAttachmentBlending addBlending;
        addBlending.blend = true;
        addBlending.colorSourceBlendFactor = neon::BlendFactor::ONE;
        addBlending.colorDestinyBlendFactor = neon::BlendFactor::ONE;
        addBlending.alphaSourceBlendFactor = neon::BlendFactor::ONE;
        addBlending.alphaDestinyBlendFactor = neon::BlendFactor::ONE;

        neon::MaterialAttachmentBlending revealBlending;
        revealBlending.blend = true;
        revealBlending.colorSourceBlendFactor = neon::BlendFactor::ZERO;
        revealBlending.colorDestinyBlendFactor =
                neon::BlendFactor::ONE_MINUS_SRC_COLOR;

        info.blending.attachmentsBlending.push_back(addBlending);
        info.blending.attachmentsBlending.push_back(revealBlending);

        auto m = std::make_shared<neon::Material>(app, "particle", info);
        m->getUniformBuffer()->uploadData(0, 0);
        return m;
    }

    std::shared_ptr<neon::Material>
    createScreenMaterial(neon::Application* app,
                         std::shared_ptr<neon::FrameBuffer> frameBuffer,
                         const std::shared_ptr<neon::Texture>& accumulation,
                         const std::shared_ptr<neon::Texture>& reveal) {
        auto shader = createShader(app, "screen",
                                   "screen.vert", "screen.frag");

        std::vector<neon::ShaderUniformBinding> bindings{
            neon::ShaderUniformBinding::image(),
            neon::ShaderUniformBinding::image()
        };

        auto descriptor = std::make_shared<neon::ShaderUniformDescriptor>(
            app, "screen", bindings);

        neon::MaterialCreateInfo info(std::move(frameBuffer), shader);
        info.descriptions.vertex.push_back(
            neon::deferred_utils::DeferredVertex::getDescription());
        info.descriptions.uniform = descriptor;

        neon::MaterialAttachmentBlending blending;
        blending.blend = true;
        blending.alphaSourceBlendFactor = neon::BlendFactor::ZERO;
        blending.alphaDestinyBlendFactor = neon::BlendFactor::ONE;

        info.blending.attachmentsBlending.push_back(blending);

        auto material = std::make_shared<neon::Material>(
            app, "screen", info);
        material->getUniformBuffer()->setTexture(0, accumulation);
        material->getUniformBuffer()->setTexture(1, reveal);
        return material;
    }


    std::shared_ptr<neon::Material>
    createPlaneMaterial(neon::Application* app,
                        std::shared_ptr<neon::FrameBuffer> frameBuffer) {
        auto shader = createShader(app, "plane",
                                   "plane.vert", "plane.frag");

        neon::MaterialCreateInfo info(std::move(frameBuffer), shader);
        info.topology = neon::PrimitiveTopology::LINE_STRIP;
        info.descriptions.vertex.
                push_back(PlaneVertexData::getDescription());
        info.descriptions.instance.push_back(
            PlaneInstanceData::getDescription());

        return std::make_shared<neon::Material>(app, "plane", info);
    }


    std::shared_ptr<neon::ShaderUniformDescriptor>
    getParticleModelUniformDescriptor(neon::Application* app) {
        static std::shared_ptr<neon::ShaderUniformDescriptor> descriptor =
                nullptr;
        if(descriptor == nullptr) {
            std::vector<neon::ShaderUniformBinding> globalBindings = {
                {
                    neon::UniformBindingType::BUFFER,
                    sizeof(ParticleClusterData)
                },
            };

            descriptor = std::make_shared<neon::ShaderUniformDescriptor>(
                app, "particle", globalBindings);
        }

        return descriptor;
    }

    std::unique_ptr<neon::Model>
    createParticleModel(neon::Application* app,
                        const std::shared_ptr<neon::Material>& material) {
        constexpr uint32_t MAX_INSTANCES = 50000000;

        std::vector<float> vertices = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            -0.5f, 0.5f, 0.0f,
            0.5f, 0.5f, 0.0f
        };
        std::vector<uint32_t> indices = {0, 1, 2, 1, 3, 2};

        auto mesh = std::make_shared<neon::Mesh>(app, "particle", material);
        mesh->uploadVertices(vertices);
        mesh->uploadIndices(indices);

        neon::ModelCreateInfo info;
        info.meshes.push_back(mesh);
        info.maximumInstances = MAX_INSTANCES;
        info.uniformDescriptor = getParticleModelUniformDescriptor(app);
        info.defineInstanceType<ParticleInstancePosition,
            ParticleInstanceTimestamp>();
        info.shouldAutoFlush = false;

        return std::make_unique<neon::Model>(app, "particle", info);
    }

    std::shared_ptr<neon::Model>
    createScreenModel(neon::Application* app,
                      const std::shared_ptr<neon::Material>& material) {
        auto model = neon::deferred_utils::createScreenModel(
            app,
            neon::ModelCreateInfo(),
            "screen"
        );
        model->addMaterial(material);
        return model;
    }

    std::shared_ptr<neon::Model>
    createPlaneModel(neon::Application* app,
                     const std::shared_ptr<neon::Material>& material) {
        constexpr uint32_t MAX_INSTANCES = 2;

        std::vector<float> vertices = {0.0f, 1.0f, 2.0f, 3.0f};
        std::vector<uint32_t> indices = {0, 1, 2, 3, 0};

        auto mesh = std::make_shared<neon::Mesh>(app, "plane", material);
        mesh->uploadVertices(vertices);
        mesh->uploadIndices(indices);

        neon::ModelCreateInfo info;
        info.meshes.push_back(mesh);
        info.maximumInstances = MAX_INSTANCES;
        info.defineInstanceType<PlaneInstanceData>();

        return std::make_unique<neon::Model>(app, "plane", info);
    }


    neon::InputDescription ParticleVertexData::getDescription() {
        neon::InputDescription description(
            sizeof(ParticleVertexData),
            neon::InputRate::VERTEX
        );
        description.addAttribute(3, 0);

        return description;
    }

    neon::InputDescription ParticleInstancePosition::getDescription() {
        neon::InputDescription description(
            sizeof(ParticleInstancePosition),
            neon::InputRate::INSTANCE
        );
        description.addAttribute(3, 0);

        return description;
    }

    neon::InputDescription ParticleInstanceTimestamp::getDescription() {
        neon::InputDescription description(
            sizeof(ParticleInstanceTimestamp),
            neon::InputRate::INSTANCE
        );
        description.addAttribute(1, 0);

        return description;
    }

    neon::InputDescription PlaneVertexData::getDescription() {
        neon::InputDescription description(
            sizeof(PlaneVertexData),
            neon::InputRate::VERTEX
        );
        description.addAttribute(1, 0);

        return description;
    }

    neon::InputDescription PlaneInstanceData::getDescription() {
        neon::InputDescription description(
            sizeof(PlaneInstanceData),
            neon::InputRate::INSTANCE
        );
        description.addAttribute(3, 0);
        description.addAttribute(3, 12);
        description.addAttribute(3, 24);
        description.addAttribute(3, 36);
        return description;
    }

    void initGameObjects(neon::Room* room,
                         ViSimplModel& visimpl,
                         NeonModel& model) {
        room->getCamera().lookAt(rush::Vec3f(0.0f, 0.0f, 1.0f));
        auto f = room->getCamera().getFrustum();
        room->getCamera().setFrustum(f.withNear(10).withFar(100000));

        auto playerGO = room->newGameObject();
        playerGO->setName("Player");
        auto player = playerGO->newComponent<PlayerComponent>();
        auto events = playerGO->newComponent<
            EventContainerComponent>(visimpl);
        model.player = player;
        model.eventContainer = events;

        auto updaterGO = room->newGameObject();
        updaterGO->setName("Updater");
        auto updater = updaterGO->newComponent<GlobalUpdaterComponent>(
            visimpl, player);
        updaterGO->newComponent<PerformanceComponent>();
        updaterGO->newComponent<neon::LogComponent>();
        updaterGO->newComponent<neon::DebugOverlayComponent>(true, 100);
        model.globalUpdater = updater;

        auto movementGO = room->newGameObject();
        movementGO->setName("Movement");
        model.camera = movementGO->newComponent<CameraControllerComponent>();

        auto planeModel = room->getApplication()->getAssets().get<
            neon::Model>(
            "plane");

        if(planeModel.has_value()) {
            auto planeSystem = room->newGameObject();
            planeSystem->setName("Plane System");
            planeSystem->newComponent<PlaneSystemComponent>(
                visimpl, planeModel.value());
            planeSystem->newComponent<PlanesControllerComponent>(visimpl);
        }

        auto screenModel = room->getApplication()->getAssets().get<
            neon::Model>(
            "screen");
        if(screenModel.has_value()) {
            auto testGO = room->newGameObject();
            testGO->setName("Screen Model");
            testGO->newComponent<
                neon::GraphicComponent>(screenModel.value());
        }
    }
}
