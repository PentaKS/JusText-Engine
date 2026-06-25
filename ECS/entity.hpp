#pragma once
#include "../graphics/Block.hpp"
#include "components.hpp"
#include <map>

class Entity {

    int id = 0; 
    string type = "default";
    bool alive = true;
    Entity(int ID, const string& Type):id(ID), type(Type)
    {
    }
public:
    shared_ptr<Block> Shape;
    shared_ptr<Transform> Transform;
    shared_ptr<Score> Score;
    shared_ptr<Acceleration> Acceleration;
    shared_ptr<Gravity> Gravity;

    // Entity(shape2d shape) : Block(shape)
    // {}
    // Entity(int px, int py,int width, int height) : Block(px, py, width, height)
    // {}

    // Entity(vector2d position,vector2d dimension) : Block(position, dimension)
    // {}

    int Id() {return id;}
    string Type() {return type;}
    bool Alive () {return alive;}
    void Destroy() {alive = false;}

    friend class EntityManager;
};

typedef vector<shared_ptr<Entity>> EntityVec;
typedef map<string, EntityVec> EntityMap;

class EntityManager {
    EntityVec All_Entities;
    EntityMap Mapped_Entities;
    EntityVec Queued_entities;
    int total_entities = 0;

    void removedeadentities(EntityVec& vec);
public:
    EntityManager(){}
    void update();
    shared_ptr<Entity> add_entity(const string& type);
    EntityVec get_all_entities() const {return All_Entities;}
    EntityMap get_mapped_entities () const {return Mapped_Entities;}
    EntityVec get_mapped_entities (const string & type) {return Mapped_Entities[type];}
};

shared_ptr<Entity> EntityManager::add_entity(const string& type) {
    // auto e = make_shared<Entity>(total_entities++, type);
    auto e = shared_ptr<Entity> (new Entity(total_entities++, type));

    Queued_entities.push_back(e);
    return e;
}

void EntityManager::removedeadentities(EntityVec& vec) {
    for (auto i = 0; i < vec.size();) {
        if (vec[i]->Alive() == false) {
            vec.erase(vec.begin() + i);
        } else {
            ++i;
        }
    }
}

void EntityManager::update() {
    for( auto & e : Queued_entities) {
        All_Entities.push_back(e);
        Mapped_Entities[e->Type()].push_back(e);
    }

    removedeadentities(All_Entities);

    for (auto & p : Mapped_Entities){
        removedeadentities(p.second);
    }


    Queued_entities.clear();
}
