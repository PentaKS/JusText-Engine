#pragma once
#include "ECS/entity.hpp"
#include "ECS/systems.hpp"
#include "assets/ascii_arts.hpp"

class Game {
protected:
    EntityManager Game_Entities;
    Screen        Game_Screen;
    int total_frames = 0;
    string platform;

    int spwan_rate = 80;
    float spwan_speed = -0.8;

    void MainMenu();
    void Instructions(bool one_time);
    void GameOver();

    void spwan_player();
    void create_animated_trail();
    int key_frame = 0;
    void play_animation_trail();

    void spwan_Asteroid();

    int ammo_in_magzine = 0;
    void refil_ammo();
    float bullet_speed = 1.2;
    void spwan_bullet();

    void spwan_random_partiles (int rate = 20, float speed = -0.3);
    void check_collisions_with_player();
    void check_player_input ();

public:
    Game(int screenwidth, int screenheight): Game_Screen(screenwidth, screenheight, ' '){}

    void run() {
        platform = System::ask_platform();

        System::cls(platform);
        MainMenu();
        System::cls(platform);

        bool is_first_time = true;
        spwan_player();
        Game_Entities.update();
        create_animated_trail();
        time_t start = time(nullptr);
        int fps = 0;
        int score = 0;

        while(Game_Entities.get_mapped_entities("player")[0]->Alive() == true) {
            Instructions(is_first_time);
            is_first_time = false;

            Game_Screen.clear();
            check_player_input();
            Game_Entities.update();
            play_animation_trail();
            spwan_Asteroid();

            for (auto a : Game_Entities.get_mapped_entities("asteroid")) {
                if (a->Transform->Position->x > 0){
                    System::movement(a);
                }
                else {
                    a->Destroy();
                    score+=a->Score->score_val;
                }
            }

            spwan_random_partiles(20, -0.6);

            for (auto p : Game_Entities.get_mapped_entities("particle")) {
                if (p->Transform->Position->x > 0) {
                    System::movement(p);
                } else {
                    p->Destroy();
                    break;
                }
            }
            
            refil_ammo();

            for (auto b : Game_Entities.get_mapped_entities("bullet")) {

                auto ci  = System::collision(b, Game_Entities.get_mapped_entities("asteroid"));
                if(ci.hit==false)
                {
                    if (b->Transform->Position->x < Game_Screen.Width()) {
                        System::movement(b);
                    } else if (b->Transform->Position->x >= Game_Screen.Width()) {
                        if (b->Alive() == true)
                            b->Destroy();
                    }
                } else {
                    score+=2*ci.score;
                    // Game_Entities.get_mapped_entities("asteroid")[ci.index]->Destroy();
                }
            }

            Game_Entities.update();
            check_collisions_with_player();


            System::render(Game_Entities, Game_Screen);

            Game_Screen.display();

            System::reset_cursor(platform);

            total_frames++;
            time_t end = time(nullptr);
            if (end - start == 1){
                fps = 1000/total_frames;
            }
            cout << "frame:" << total_frames << " fps: " << fps << " score:" << score << " Ammo " << dash_printer("[","/"," ","]", 10, ammo_in_magzine);

        }

        cout << "GAME OVER" << endl;
        GameOver();
        Game_Screen.display();
    }
};

////////////scenes
/////////////////////////////

void Game::MainMenu(){
    Text Start_Game;
    Start_Game.Text_Lines = (vector<string>({
        "# WELCOME TO STAR ``SHOOTER`` #",
        "# ! READY PLAYER TO SAIL INTO SPACE ! #",
        "",
        "# SELECT DIFFICULTY TO PROCEED (press the number) #",
        "",
        "1.  EASY ",
        "2.  NORMAL ",
        "3.  HARD  "
    }));
    Game_Screen.draw(Start_Game, 20, 3);
    Game_Screen.display();

    bool selected = false;
    spwan_player();
    Game_Entities.get_mapped_entities("player")[0]->Transform->Position->y+=10;

    while (selected == false) {
        spwan_random_partiles(100, -1);

        Game_Entities.update();
        for(auto p: Game_Entities.get_mapped_entities("particle")) {
           if (p->Transform->Position->x > 0) {
                System::movement(p);
            } else {
                p->Destroy();
            }
        }
        for(auto p: Game_Entities.get_mapped_entities("particle")) {
            Game_Screen.draw(p->Shape->shape);
        }
        Game_Screen.draw(Game_Entities.get_mapped_entities("player")[0]->Shape->shape);
        Game_Screen.draw(Start_Game, 20, 3);
        Game_Screen.display();

        char c = 'c';
        if (kbhit()) {
            c = getch();
        if (c == '1') {
            spwan_rate = 80; 
            spwan_speed = -0.8;
            selected = true;
        } else if (c == '2') {
            spwan_rate = 55; 
            spwan_speed = -1.5;
            selected = true;
        } else if (c == '3') {
            spwan_rate = 40; 
            spwan_speed = -2.5;
            selected = true;
        } else {
            cout << "# please choose out of 1, 2, 3 # " << Game_Entities.get_all_entities().size();
        }
    }
        if(platform == "1"){
        system(" ");
        cout << "\033[H";
        cout << flush;
        } 
        else{
            cout << "\033[H";
            cout << flush;
        }
    }

    for (auto p : Game_Entities.get_all_entities()) {
        p->Destroy();
    }
    // Game_Entities.update();

    
}


void Game::Instructions(bool one_time)
{
    if (one_time == true) {
        Block Start_Game(10, 5, Game_Screen.Width()/4-1, Game_Screen.Height()/2);
        Start_Game.set_inner_text(vector<string>({
            "# INSTRUCTIONS #",
            "",
            "1. use `W` and `S` to move up and down",
            "2. use <SPACE> to shoot",
            "# ESCAPE OR DESTROY THE INCOMING ASTEROIDS ",
            "# YOU CAN ONLY SHOOT IF YOUR MAGZINE HAS AMMO",
            "# AMMO WILL REFIL OVER TIME",
            "```````PRESS ANY KEY TO CONTINUE```````````"
        }), 3);

        Game_Screen.draw(Start_Game);
        Game_Screen.display();

        char c = 'c';
        c = getch();
    }
}

void Game::GameOver()
{
    Block game_over_window(Game_Screen.Width()/4 - 5, Game_Screen.Height()/2 - 5, 20, 10);
    game_over_window.set_inner_text(vector<string>{"you played well ","try again next time <3"});

    Game_Screen.draw(game_over_window);
}


////////////spwan and mechanisms
/////////////////////////////

void Game::spwan_player() {
    auto p = Game_Entities.add_entity("player");
    p->Transform = make_shared<Transform>(Vector2d(10, 4), Vector2d(3, 3));
    p->Shape = make_shared<Block>(p->Transform->Position, Vector2d(8, 3));
    p->Shape->set_inner_text(player, 0, 0);
    Game_Entities.update();
}
void Game::create_animated_trail() {
    auto p = Game_Entities.get_mapped_entities("player")[0];
    // cout << p.size();
    auto t = Game_Entities.add_entity("trail");
    /////// require something that is constrained to p.transform.position pointer but also changable 
    t->Transform = make_shared<Transform>(Vector2d(p->Transform->Position->x - p->Shape->Width(),p->Transform->Position->y), Vector2d(0, 0));
    t->Transform->Position->x -= p->Shape->Width();
    t->Shape = make_shared<Block>(t->Transform->Position, Vector2d(5, 3));
    Game_Entities.update();
}

void Game::play_animation_trail() {
    auto p = Game_Entities.get_mapped_entities("player")[0];
    auto t = Game_Entities.get_mapped_entities("trail")[0];
    if (total_frames % 10 == 0) {
        int num = key_frame % 6;
        t->Shape->set_inner_text(trails[num], 0, 0);
        key_frame++;
    }
    // t->Transform->set_position(Vector2d{p->Shape->Position->x - 9, p->Shape->Position->y});
    // t->Shape->set_position(make_shared<Vector2d>(p->Transform->Position->x - 9,p->Transform->Position->y));
    ///////// pointer changed so shape also has to have that pointer
    t->Transform->Position = make_shared<Vector2d>(p->Transform->Position->x - 9,p->Transform->Position->y);
    t->Shape->set_position(t->Transform->Position);
}
void Game::spwan_Asteroid() {
    if (total_frames % spwan_rate == 0) {
        int y_range = Game_Screen.Height();
    
        time_t t= time(nullptr);
        srand(t); 
        int cy = rand() % y_range;
        int random_type = rand() % 2;
        if (random_type == 0) {
            int random_shade = rand() % 2;
            auto e = Game_Entities.add_entity("asteroid");
            e->Transform = make_shared<Transform>(Vector2d(Game_Screen.Width()/2, cy), Vector2d(spwan_speed, 0));
            e->Shape = make_shared<Block>(e->Transform->Position, Vector2d(4, 3));
            e->Shape->set_inner_text(Asteroids_small[random_shade], 0, 0);
            e->Score = make_shared<Score>(100);
        } else if (random_type == 1) {
            int random_shade = rand() % 2;
            auto e = Game_Entities.add_entity("asteroid");
            e->Transform = make_shared<Transform>(Vector2d(Game_Screen.Width()/2, cy), Vector2d(spwan_speed, 0));
            e->Shape = make_shared<Block>(e->Transform->Position, Vector2d(10, 7));
            e->Shape->set_inner_text(Asteroids_large[random_shade], 0, 0);
            e->Score = make_shared<Score>(500);
        }
    }
    Game_Entities.update();
}

void Game::refil_ammo() {
    if (total_frames % 200 == 0 && ammo_in_magzine < 10) {
        ammo_in_magzine++;
    }
    cout <<"current ammo: "<< ammo_in_magzine;
}

void Game::spwan_bullet() {
    auto p = Game_Entities.get_mapped_entities("player")[0];
    if (ammo_in_magzine > 0) {
        auto b = Game_Entities.add_entity("bullet");
        b->Transform = make_shared<Transform>(Vector2d(p->Transform->Position->x ,p->Transform->Position->y + 1), Vector2d(bullet_speed, 0));
        b->Shape = make_shared<Block>(b->Transform->Position, Vector2d(2, 1));
        b->Shape->set_inner_text(vector<string>{">>"}, 0, 0);
    } else {
    }
}
void Game::spwan_random_partiles (int rate, float speed) {
     if (total_frames % rate == 0) {
    int y_range = Game_Screen.Height();
    
    int cy = rand() % y_range;
    auto e = Game_Entities.add_entity("particle");
        e->Transform = make_shared<Transform>(Vector2d(Game_Screen.Width()/2, cy), Vector2d(speed, 0));
        e->Shape = make_shared<Block>(e->Transform->Position, Vector2d(1, 1));
        e->Shape->set_inner_text(vector<string>{"."}, 0, 0);
    }
    Game_Entities.update();
}
void Game::check_collisions_with_player() {

    auto p  = Game_Entities.get_mapped_entities("player")[0];
    auto start = p->Transform->Position;
    auto dims = p->Shape->get_dimensions();
    auto end = *start+dims;
    
    for (auto & a : Game_Entities.get_mapped_entities("asteroid")) {
        auto a_start = a->Transform->Position;
        auto a_dims = a->Shape->get_dimensions();
        auto a_end = *a_start + a_dims;
        if (end.x >= a_start->x && start->y >= a_start->y && start->y <= a_end.y && start->x <= a_end.x) {
            p->Destroy();
            // cout << end.x << ">" << a_start->x;
        } else {
            // cout << "looks good" << dims.x << "," << dims.y;
        }
    }
}
void Game::check_player_input () {
    switch (System::user_input()) {
        case UP: {
            Game_Entities.get_mapped_entities("player")[0]->Transform->Position->y--;
            break;
        }
        case DOWN: {
            Game_Entities.get_mapped_entities("player")[0]->Transform->Position->y++;
            break;
        }
        case ATTACK: {
            spwan_bullet();
            if(ammo_in_magzine>0)
                ammo_in_magzine--;
        }
    }
}