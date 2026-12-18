#include "h.h"
#include "state.h"

// Returns 0 for OK, 1 for Error, 2 for Desync
int INFOHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a INFO JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "INFO"){ SDL_Log("Not a INFO JSON packet for, "); ok = false; }
    else if(!data.contains("id")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("type")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("health")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("mhealth")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("team")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("ammo")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("mammo")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("chucked")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("state")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    
    else if(!data.contains("pcount")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("phealth")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("pmhealth")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("pclass")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("pstate")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("plstate")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }

    else if(!data.contains("otype")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("olstate")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("otarget")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("oorigin")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }
    else if(!data.contains("oid")){ SDL_Log("Missing property for INFO in JSON packet for, "); ok = false; }

    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    p.id = data["id"].get<std::string>();
    p.type = static_cast<Class>(data["type"].get<int>());
    p.health = data["health"].get<int>();
    p.team = data["team"].get<int>();
    p.ammo = data["ammo"].get<int>();
    p.mammo = data["mammo"].get<int>();
    p.chucked = data["chucked"].get<bool>();
    p.index = data["index"].get<int>();
    p.state = static_cast<State>(data["state"].get<int>());

    SDL_Time stamp;
    if(!SDL_GetCurrentTime(&stamp)){ SDL_Log("Error in SDL_GetCurrentTime(): %s\n", SDL_GetError()); return 1; }
    p.lstate = data["lstate"].get<Uint64>() + p.timeoffset;

    g.pcount = data["pcount"].get<int>();
    g.phealth = data["phealth"].get<std::vector<int>>();
    g.pmhealth = data["pmhealth"].get<std::vector<int>>();
    g.pclass = data["pclass"].get<std::vector<Class>>();
    g.pteam = data["pteam"].get<std::vector<bool>>();
    g.pstate = data["pstate"].get<std::vector<State>>();
    g.plstate.assign(data["plstate"].size(), 0);
    for(int i = 0; i < data["plstate"].size(); ++i){ g.plstate[i] = data["plstate"][i].get<Uint64>() + p.timeoffset; }

    g.oid = data["oid"].get<std::vector<std::string>>();
    g.oorigin = data["oorigin"].get<std::vector<int>>();
    g.otarget = data["otarget"].get<std::vector<int>>();
    g.otype = data["otype"].get<std::vector<int>>();
    g.olstate.assign(data["olstate"].size(), 0);
    for(int i = 0; i < data["olstate"].size(); ++i){ g.olstate[i] = data["olstate"][i].get<Uint64>() + p.timeoffset; }

    g.hit.assign(g.pcount, -1023);

    return 0;
}
int BLOCKHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a BLOCK JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "BLOCK"){ SDL_Log("Not a BLOCK JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for BLOCK in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for BLOCK in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();

    g.pstate[i] = State::block;
    g.plstate[i] = data["lstate"].get<Uint64>() + p.timeoffset;
    
    return 0;
}
int UNBLOCKHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a UNBLOCK JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "UNBLOCK"){ SDL_Log("Not a UNBLOCK JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for UNBLOCK in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for UNBLOCK in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();

    g.pstate[i] = State::unblock;
    g.plstate[i] = data["lstate"].get<Uint64>() + p.timeoffset;
    
    return 0;
}
int FIREHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a FIRE JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "FIRE"){ SDL_Log("Not a FIRE JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for FIRE in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for FIRE in JSON packet for, "); ok = false; }
    else if(!data.contains("type")){ SDL_Log("Missing property for FIRE in JSON packet for, "); ok = false; }
    else if(!data.contains("target")){ SDL_Log("Missing property for FIRE in JSON packet for, "); ok = false; }
    else if(!data.contains("id")){ SDL_Log("Missing property for FIRE in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();
    if(i == p.index){
        if(p.ammo <= 0){ return 2; }
        p.ammo -= 1;
        p.chucked = false;
    }

    g.oid.push_back(data["id"].get<std::string>());
    g.otype.push_back(data["type"].get<int>());
    g.otarget.push_back(data["target"].get<int>());
    g.oorigin.push_back(i);
    g.olstate.push_back(data["lstate"].get<Uint64>() + p.timeoffset);
    g.pstate[i] = State::fire;
    g.plstate[i] = data["lstate"].get<Uint64>() + p.timeoffset;
    g.fireTimes.push_back(data["lstate"].get<Uint64>() + p.timeoffset);
    g.fireTypes.push_back(data["type"].get<int>());
    
    return 0;
}
int PRERELOADHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a PRERELOAD JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "PRERELOAD"){ SDL_Log("Not a PRERELOAD JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for PRERELOAD in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for PRERELOAD in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();

    g.pstate[i] = State::reload;
    g.plstate[i] = data["lstate"].get<Uint64>() + p.timeoffset;
    
    return 0;
}
int PRECHUCKHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a PRECHUCK JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "PRECHUCK"){ SDL_Log("Not a PRECHUCK JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for PRECHUCK in JSON packet for, "); ok = false; }
    else if(!data.contains("lstate")){ SDL_Log("Missing property for PRECHUCK in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();

    g.pstate[i] = State::chuck;
    g.plstate[i] = data["lstate"].get<Uint64>() + p.timeoffset;
    
    return 0;
}
int HITHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a HIT JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "HIT"){ SDL_Log("Not a HIT JSON packet for, "); ok = false; }
    else if(!data.contains("index")){ SDL_Log("Missing property for HIT in JSON packet for, "); ok = false; }
    else if(!data.contains("health")){ SDL_Log("Missing property for HIT in JSON packet for, "); ok = false; }
    else if(!data.contains("id")){ SDL_Log("Missing property for HIT in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int i = data["index"].get<int>();
    if(i == p.index){ p.health = data["health"].get<int>(); }

    g.hit[i] = SDL_GetTicks();
    g.phealth[i] = data["health"].get<int>();
    
    int w{0};
    std::string id = data["id"].get<std::string>();
    while(w < g.oid.size()){ if(g.oid[w] == id){ break; } ++w; }
    if(w != g.oid.size()){
        g.oid.erase(g.oid.begin() + w);
        g.olstate.erase(g.olstate.begin() + w);
        g.oorigin.erase(g.oorigin.begin() + w);
        g.otarget.erase(g.otarget.begin() + w);
        g.otype.erase(g.otype.begin() + w);
    }
    
    return 0;
}
int KINGHandler(Player &p, Game &g, nlohmann::json &data){
    bool ok{true};
    if(!data.contains("act")){ SDL_Log("Not a KING JSON packet for, "); ok = false; }
    else if(data["act"].get<std::string>() != "KING"){ SDL_Log("Not a KING JSON packet for, "); ok = false; }
    else if(!data.contains("id")){ SDL_Log("Missing property for KING in JSON packet for, "); ok = false; }
    if(!ok){ std::string str = data.dump(); SDL_Log("%s\n", str.c_str()); return 1; }

    int w{0};
    std::string id = data["id"].get<std::string>();
    while(w < g.oid.size()){ if(g.oid[w] == id){ break; } ++w; }
    if(w != g.oid.size()){
        g.oid.erase(g.oid.begin() + w);
        g.olstate.erase(g.olstate.begin() + w);
        g.oorigin.erase(g.oorigin.begin() + w);
        g.otarget.erase(g.otarget.begin() + w);
        g.otype.erase(g.otype.begin() + w);
    }
    
    return 0;
}

// Returns 0 for Nothing, 1 for Error, 2 for INFO
int sockHandler(Socket &sock, Player &p, Game &g){
    sock.poll();
    if(!sock.getState()){ SDL_Log("Error in polling server\n"); return 1; }
    std::string set = sock.consume();
    if(!sock.getState()){ SDL_Log("Error in consuming\n"); return 1; }
    
    if(set.size() > 0){
        try{
            nlohmann::json data = nlohmann::json::parse(set);
            if(!data.contains("act")){ SDL_Log("Missing act property in JSON packet for, %s\n", set.c_str()); return 1; }
            std::string act = data["act"].get<std::string>();

            if(act == "INFO"){ if(INFOHandler(p, g, data)){ SDL_Log("Error in INFOHandler\n"); return 1; } }
            else if(act == "BLOCK"){ if(BLOCKHandler(p, g, data)){ SDL_Log("Error in BLOCKHandler\n"); return 1; } }
            else if(act == "UNBLOCK"){ if(UNBLOCKHandler(p, g, data)){ SDL_Log("Error in UNBLOCKHandler\n"); return 1; } }
            else if(act == "FIRE"){ if(FIREHandler(p, g, data)){ SDL_Log("Error in FIREHandler\n"); return 1; } }
            else if(act == "PRERELOAD"){ if(PRERELOADHandler(p, g, data)){ SDL_Log("Error in PRERELOADHandler\n"); return 1; } }
            else if(act == "PRECHUCK"){ if(PRECHUCKHandler(p, g, data)){ SDL_Log("Error in PRECHUCKHandler\n"); return 1; } }
            else if(act == "HIT"){ if(HITHandler(p, g, data)){ SDL_Log("Error in HITHandler\n"); return 1; } }
            else if(act == "KING"){ if(KINGHandler(p, g, data)){ SDL_Log("Error in KINGHandler\n"); return 1; } }
        }
        catch(nlohmann::json::exception &e){ SDL_Log("JSON parsing error in connection for %s: %s\n", set.c_str(), e.what()); return 1; }
        catch(std::exception &e){ SDL_Log("Exception in connection for, %s: %s\n", set.c_str(), e.what()); return 1; }
        catch(...){ SDL_Log("Unknown error in connection for, %s\n", set.c_str()); return 1; }
    }

    return 0;
}