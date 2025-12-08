//
// Created by abige on 05/06/2024.
//

#include "Snapshoter.hpp"

#include <QDebug>

std::shared_ptr<Snapshot> Snapshoter::getSnapshot(int objectId)
{
    auto &states = snapshots[objectId].second;
    std::shared_ptr<Snapshot> last = nullptr;
    if (states.size() != 0)
    {
        last = states.back();
        states.pop_back();
    }

    validate();
    return last;
}

void Snapshoter::setSnapshot(int objectId, saveData& data)
{
    snapshots[objectId].first = data.first;
    snapshots[objectId].second.push_back(data.second);

    validate();
}

void Snapshoter::validate()
{
    auto tmp = snapshots;

    for (auto [id, data] : tmp)
    {
        if (data.first.expired())
            snapshots.erase(id);
    }
}
