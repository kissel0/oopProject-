#pragma once
#include "SaveData.h"

class IGameSession {
public:
    virtual ~IGameSession() = default;
    virtual void start(bool loaded = false) = 0;
    virtual bool restore(const SaveData &data) = 0;
};