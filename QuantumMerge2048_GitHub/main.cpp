#define SDL_MAIN_HANDLED
#include "cppgraphics.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <iostream>
#include <array>
#include <vector>
#include <queue>
#include <fstream>
#include <algorithm>
#include <string>

using namespace std;

/* =========================
   GRID (ARRAY)
========================= */
using Grid = array<array<int,4>,4>;

/* =========================
   QUEUE (EVENTS)
========================= */
queue<int> eventQueue;

/* =========================
   TREE (GAME STATES)
========================= */
struct TreeNode {
    Grid grid;
    int score;
    vector<TreeNode*> children;
};

TreeNode* root = nullptr;
TreeNode* currentNode = nullptr;

/* =========================
   GRAPH (STATE CONNECTIONS)
========================= */
vector<vector<int>> graph;   // adjacency list

/* =========================
   LINKED LIST (MOVE HISTORY)
========================= */
struct MoveNode {
    Grid grid;
    int score;
    MoveNode* prev;
    MoveNode* next;
    MoveNode(const Grid& g, int s) : grid(g), score(s), prev(nullptr), next(nullptr) {}
};

MoveNode* head = nullptr; // Start of the list
MoveNode* tail = nullptr; // End of the list

void addMove(const Grid& g, int s) {
    MoveNode* node = new MoveNode(g, s);
    if(!head){
        head = tail = node;
    } else {
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
}

bool undoMove(Grid& g, int& s) {
    if(!tail || !tail->prev) return false; // Can't undo initial state
    tail = tail->prev;
    g = tail->grid;
    s = tail->score;
    tail->next = nullptr;
    return true;
}

/* =========================
   SCORE
========================= */
int score = 0;

/* =========================
   SOUND
========================= */
Mix_Chunk* mergeSound = nullptr;
Mix_Chunk* scoreSound = nullptr;
Mix_Music* gameOverMusic = nullptr;

/* =========================
   GRID FUNCTIONS
========================= */
Grid new_grid() {
    Grid g{};
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            g[i][j]=0;
    return g;
}

bool is_full(const Grid& g) {
    for(auto& r:g)
        for(int v:r)
            if(v==0) return false;
            
    return true;
}

void new_number(Grid& g) {
    if(is_full(g)) return;
    int x,y;
    do {
        x = cg::random_int(3);
        y = cg::random_int(3);
    } while(g[x][y]!=0);
    g[x][y]=2;
}

/* =========================
   DRAW
========================= */
void draw(const Grid& g) {
    cg::set_background_color(cg::Black);
    cg::set_fill_color(cg::White);
    cg::set_color(cg::Black);
    cg::clear();

    for(int x=0;x<4;x++)
        for(int y=0;y<4;y++) {
            cg::rectangle(100+x*150,100+y*150,150,150);
            if(g[x][y]!=0)
                cg::text_centered(to_string(g[x][y]),175+x*150,175+y*150,40);
        }

    cg::set_color(cg::White);
    cg::text("Score: "+to_string(score),50,30,24);
}

/* =========================
   MOVEMENT
========================= */
void squash_col(array<int,4>& c) {
    for(int d=3; d>=0; d--) {
        int s=d-1;
        while(s>=0 && c[s]==0) s--;
        if(s<0) break;

        if(c[d]==0) {
            swap(c[d],c[s]);
            d++;
        }
        else if(c[d]==c[s]) {
            c[d]*=2;
            score+=c[d];

            // Play sounds
            if(mergeSound) Mix_PlayChannel(-1, mergeSound, 0);
            if(scoreSound) Mix_PlayChannel(-1, scoreSound, 0);

            c[s]=0;
        }
    }
}

void flip_v(Grid& g){
    for(int i=0;i<4;i++){
        swap(g[i][0],g[i][3]);
        swap(g[i][1],g[i][2]);
    }
}

void flip_d(Grid& g){
    for(int i=0;i<4;i++)
        for(int j=i+1;j<4;j++)
            swap(g[i][j],g[j][i]);
}

void squash(Grid& g,int key) {
    if(key==cg::KeyLeft||key==cg::KeyRight) flip_d(g);
    if(key==cg::KeyUp||key==cg::KeyLeft) flip_v(g);

    for(int i=0;i<4;i++) squash_col(g[i]);

    if(key==cg::KeyUp||key==cg::KeyLeft) flip_v(g);
    if(key==cg::KeyLeft||key==cg::KeyRight) flip_d(g);
}

/* =========================
   HIGH SCORES (ONLY HIGHEST VALUE)
========================= */
void showHighScores() {
    cg::clear();
    cg::set_color(cg::White);
    cg::set_background_color(cg::Black);

    int screenWidth = 800;

    cg::text_centered("WELCOME TO QUANTUM MERGE 2048", screenWidth/2, 100, 28);
    cg::text_centered("HIGHEST SCORE", screenWidth/2, 150, 32);

    ifstream fin("score.txt");
    vector<int> scores;
    int s;
    while(fin >> s) scores.push_back(s);
    fin.close();

    if(!scores.empty()) {
        int highScore = *max_element(scores.begin(), scores.end());
        cg::text_centered( to_string(highScore), screenWidth/2, 250, 48);
    } else {
        cg::text_centered("No scores yet!", screenWidth/2, 250, 36);
    }

    cg::text_centered("Press any key to return...", screenWidth/2, 600, 20);
    cg::wait_until_keypressed();
}

/* =========================
   SAVE SCORE
========================= */
void saveScoreSorted() {
    vector<int> scores;
    ifstream in("score.txt");
    int s;
    while(in >> s) scores.push_back(s);
    in.close();

    scores.push_back(score);
    sort(scores.begin(), scores.end(), greater<int>());

    ofstream out("score.txt");
    for(int v : scores) out << v << "\n";
    out.close();
}

/* =========================
   WELCOME SCREEN
========================= */
void welcome() {
    cg::clear();
    cg::set_background_color(cg::Black);
    cg::set_color(cg::White);

    auto drawWelcome = [](){
        cg::text_centered("WELCOME TO",400,150,30);
        cg::text_centered("QUANTUM MERGE 2048",400,200,40);
        cg::text("Rules:",200,300,25);
        cg::text("1. Arrow keys to move",200,340,20);
        cg::text("2. Same numbers merge",200,370,20);
        cg::text("3. ESC to exit",200,400,20);
        cg::text("4. ENTER to start",200,430,20);
        cg::text("5. UP Arrow to see High Scores",200,460,20);
        cg::text("6. BACKSPACE during game to return",200,490,20);
        cg::text("7. Press U to undo last move",200,520,20);
    };

    drawWelcome();

    while (true) {
        int k = cg::wait_until_keypressed();
        if(k == cg::KeyReturn) break;
        if(k == cg::KeyUp) { showHighScores(); cg::clear(); drawWelcome(); }
        if(k == cg::KeyEscape) { exit(0); }
    }

    cg::clear();
}

/* =========================
   MAIN
========================= */
int main() {
    cg::create_window("Quantum Merge 2048",800,800);

    // Initialize SDL2_mixer
    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0){
        cerr << "SDL_mixer could not initialize! " << Mix_GetError() << endl;
        return -1;
    }

    mergeSound = Mix_LoadWAV("assets/merge_tile.wav");
    scoreSound = Mix_LoadWAV("assets/score.wav");
    gameOverMusic = Mix_LoadMUS("assets/gameover.mp3");

    if(!mergeSound || !scoreSound || !gameOverMusic){
        cerr << "Failed to load sound! " << Mix_GetError() << endl;
        return -1;
    }

    welcome();

    Grid grid = new_grid();
    new_number(grid);

    root = new TreeNode{grid,0,{}}; 
    currentNode = root;
    graph.push_back({});

    addMove(grid, score); // Initialize linked list with starting state

    while(cg::is_window_open()) {
        draw(grid);

        int key = cg::wait_until_keypressed();
        eventQueue.push(key);

        if(key==cg::KeyEscape){
            Mix_PlayMusic(gameOverMusic, 1);
            saveScoreSorted();
            break;
        }

        if(key==cg::KeyBackspace){
            Mix_PlayMusic(gameOverMusic, 1);
            saveScoreSorted();
            score = 0;
            welcome();
            grid = new_grid();
            new_number(grid);
            root = new TreeNode{grid,0,{}}; 
            currentNode = root;
            graph.clear();
            graph.push_back({});
            head = tail = nullptr; // Reset linked list
            addMove(grid, score);
            continue;
        }

        if(key == cg::KeyU){
            undoMove(grid, score); // Undo last move
        }

        if(key==cg::KeyUp||key==cg::KeyDown||key==cg::KeyLeft||key==cg::KeyRight){
            Grid oldGrid = grid;
            int oldScore = score;

            squash(grid,key);
            if(grid != oldGrid){
                new_number(grid);

                TreeNode* child = new TreeNode{grid,score,{}}; 
                currentNode->children.push_back(child);
                currentNode = child;

                graph.push_back({});
                graph[graph.size()-2].push_back(graph.size()-1);

                addMove(grid, score); // Add move to linked list
            } else {
                score = oldScore;
            }
        }

        if(is_full(grid)){
            Mix_PlayMusic(gameOverMusic, 1);
            saveScoreSorted();
            break;
        }
    }

    // Free sounds
    Mix_FreeChunk(mergeSound);
    Mix_FreeChunk(scoreSound);
    Mix_FreeMusic(gameOverMusic);
    Mix_CloseAudio();

    return 0;
}