//
// Created by gaeqs on 16/03/25.
//

#ifndef SNUDDALOADER_H
#define SNUDDALOADER_H

#include "types.h"
#include <filesystem>
#include <memory>

#include <H5Cpp.h>
#include <simil/loaders/LoaderHDF5Data.h>

namespace simil
{
    class SpikeData;
}

namespace visimpl
{
    class SnuddaLoader : public simil::LoaderHDF5Data
    {
      public:
        SnuddaLoader();
        virtual ~SnuddaLoader();

        virtual std::unique_ptr<simil::SimulationData> loadSimulationData(
            const std::string& networkFile, const std::string& activityFile = "") override;

        virtual std::unique_ptr<simil::Network> loadNetwork(const std::string& networkFile,
                                                            const std::string& aux = "") override;

        std::map<std::string, simil::TGIDVect> loadGroups() const;

      private:
        std::unordered_map<uint32_t, vmml::Vector3f> loadNeurons() const;
        std::unordered_map<uint32_t, vmml::Vector3f> loadSynapses() const;
        std::string _networkFilename;
        std::shared_ptr<simil::SpikeData> _simData = nullptr;
        bool _loadSynapses = false;
    };
} // namespace visimpl

#endif //SNUDDALOADER_H
