//
// Created by abige on 05/06/2024.
//

#ifndef CLAB_03_SNAPSHOTER_HPP
#define CLAB_03_SNAPSHOTER_HPP

#include "objects/BaseObject.hpp"
#include "Snapshot.hpp"

class Snapshoter {
public:
    using saveData = std::pair<std::weak_ptr<BaseObject>, std::shared_ptr<Snapshot>>;
    using MyBase = std::pair<std::weak_ptr<BaseObject>, std::vector<std::shared_ptr<Snapshot>>>;
public:
    std::shared_ptr<Snapshot> getSnapshot(int objectId);
    void setSnapshot(int objectId, saveData& data);
private:
    void validate();
    std::map<int, MyBase> snapshots;
};


#endif //CLAB_03_SNAPSHOTER_HPP
