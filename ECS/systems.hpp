#pragma once
#include "entity.hpp"
#include "../graphics/screen.hpp"


namespace System {
    void render(EntityManager& entites, Screen& Displaying_to) {
        for (auto & e : entites.get_all_entities()) {
            Displaying_to.draw(e->Shape->shape);
        }
    }

    void movement(shared_ptr<Entity> e) {
        e->Transform->Position->x += e->Transform->Velocity->x;
        e->Transform->Position->y += e->Transform->Velocity->y;
    }

    Direction user_input () {
        if (kbhit()) {
            char c = 'c';
            c = getch();
            if      (c=='a'||c=='A') return LEFT;
            else if (c=='w'||c=='W') return UP;
            else if (c=='d'||c=='D') return RIGHT;
            else if (c=='s'||c=='S') return DOWN;
            else if (c==' ')         return ATTACK;
            else                     return DEFAULT;
        }
        return DEFAULT;
    }

    collision_info collision(shared_ptr<Entity>& b, EntityVec&& vec) {

        auto start = b->Transform->Position;
        auto dims = b->Shape->get_dimensions();
        auto end = *start+dims;

        collision_info ci;
        int i = 0;
        for (auto & a : vec) {
            auto a_start = a->Transform->Position;
            auto a_dims = a->Shape->get_dimensions();

            auto a_end = *a_start + a_dims;
            if (end.x >= a_start->x && start->y >= a_start->y && start->y <= a_end.y && start->x <= a_end.x) {

                a->Destroy();
                b->Destroy();
                ci.index = i;
                ci.hit = true;
                ci.score =a->Score->score_val;
                break;
            } else {
                break;
            }
            i++;
        }
        return ci;
    }

    void reset_cursor(const string& platform) {
        if(platform == "1") {
            system(" ");
            cout << "\033[H";
            cout << flush;
        } else {
            cout << "\033[H";
            cout << flush;
        }
    }
    void cls(const string& platform) {
        if(platform == "1") system("cls");
        else system("clear");
    }

    string ask_platform () {
        string platform;
        cout << "please enter your platform (windows-1, other-2)" << endl;
        cout << ">>> ";

        while(platform!="1" || platform!="2"){
            cin >> platform;
            if (platform == "1" || platform == "2") {
                break;
            }else {
                cout << "not a valid response re-enter" <<endl;
                cout << ">>> ";
            }
        }
        return platform;
    }
}