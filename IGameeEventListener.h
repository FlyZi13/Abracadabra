#ifndef ABRACADABRA_IGAMEEEVENTLISTENER_H
#define ABRACADABRA_IGAMEEEVENTLISTENER_H

#include <string>

class  IGameeEventListener {
    public:
        virtual void OnLvlUp(const std::string& name, int lvl) = 0;

    virtual ~IGameeEventListener() = default;
};



#endif //ABRACADABRA_IGAMEEEVENTLISTENER_H