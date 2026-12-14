#define NOMINMAX
#include <windows.h>
#include <memory>
#include <string>
#include <fstream>
#include <algorithm>
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "4.4XO.h"
#include "5.5XO.h"
#include "DiamondXO.h"
#include "Four_in_a_row.h"
#include "InfinityXO.h"
#include "MemoryBoard.h"
#include "MisereXO.h"
#include "Pyramid.h"
#include "SUS.h"
#include "WordTicTacToe.h"
#include "Numerical.h"

// One window and a shared interface for all games.
namespace {
using BoardPtr = std::shared_ptr<bgf::Board<char>>;
using PlayerPtr = std::shared_ptr<bgf::Player<char>>;
enum Game { XO, FOUR4, FIVE5, DIAMOND, CONNECT4, INFINITY_XO,
            MEMORY, MISERE, PYRAMID, SUS, WORD_GAME, NUMERICAL };
const char* names[] = {"Classic XO", "4x4 XO", "5x5 XO", "Diamond XO",
    "Four in a Row", "Infinity XO", "Memory XO", "Misere XO", "Pyramid XO",
    "SUS", "Word Tic-Tac-Toe", "Numerical Tic-Tac-Toe"};
enum { GAME_LIST=1, START=2, BACK=3, RESTART=4, TYPE1=5, TYPE2=6,
       LETTER=7, CELL=100, AI_TIMER=1 };
HWND gameList, types[2], playerNames[2], statusText, letterList;
HWND cells[6][7] = {};
HFONT bigFont, uiFont, titleFont;
HBRUSH backgroundBrush, fieldBrush;
constexpr COLORREF BG=RGB(16,24,39), TILE=RGB(30,41,59), TEXT=RGB(241,245,249), BLUE=RGB(96,165,250), ORANGE=RGB(251,146,60);
constexpr int GAME_CARD=300;
HWND gameCards[12]={};
HWND hoverButton=nullptr;
WNDPROC originalButtonProc=nullptr;
LRESULT CALLBACK ButtonProc(HWND h,UINT m,WPARAM w,LPARAM l) {
    if(m==WM_MOUSEMOVE && hoverButton!=h) {
        HWND old=hoverButton; hoverButton=h;
        if(old && IsWindow(old)) InvalidateRect(old,nullptr,FALSE);
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0}; TrackMouseEvent(&t);
        InvalidateRect(h,nullptr,FALSE);
    } else if(m==WM_MOUSELEAVE && hoverButton==h) {
        hoverButton=nullptr; InvalidateRect(h,nullptr,FALSE);
    }
    return CallWindowProcA(originalButtonProc,h,m,w,l);
}
HFONT Font(int height,int weight) {
    return CreateFontA(-height,0,0,0,weight,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
}
std::vector<HWND> controls;
std::unique_ptr<bgf::GameEngine<char>> game;
std::unique_ptr<bgf::GameEngine<int>> numericalGame;
bool ActiveGame() { return game || numericalGame; }
int selectedGame=XO, rows=0, cols=0, fromRow=-1, fromCol=-1;
std::array<int,2> savedTypes{};
std::array<std::string,2> savedNames;

HWND Control(HWND parent, const char* cls, const char* text, DWORD style,
             int x,int y,int w,int h,int id=0) {
    bool button=std::string(cls)=="BUTTON";
    if(button) style=(style & ~BS_TYPEMASK)|BS_OWNERDRAW|WS_TABSTOP;
    if(std::string(cls)=="EDIT" || std::string(cls)=="COMBOBOX") style|=WS_TABSTOP;
    HWND handle=CreateWindowA(cls,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,
        parent,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleA(nullptr),nullptr);
    controls.push_back(handle);
    SendMessageA(handle,WM_SETFONT,reinterpret_cast<WPARAM>(uiFont),TRUE);
    if(button && handle) {
        auto old=reinterpret_cast<WNDPROC>(SetWindowLongPtrA(handle,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(ButtonProc)));
        if(!originalButtonProc) originalButtonProc=old;
    }
    return handle;
}
void Add(HWND combo,const char* text) { SendMessageA(combo,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(text)); }
int Selection(HWND combo) { return static_cast<int>(SendMessageA(combo,CB_GETCURSEL,0,0)); }
void Select(HWND combo,int index) { SendMessageA(combo,CB_SETCURSEL,index,0); }
void Clear(HWND hwnd) {
    KillTimer(hwnd,AI_TIMER);
    for(HWND h:controls) DestroyWindow(h);
    controls.clear(); hoverButton=nullptr;
    for(auto& card:gameCards) card=nullptr;
    for(auto& row:cells) for(auto& cell:row) cell=nullptr;
    game.reset(); numericalGame.reset(); fromRow=fromCol=-1;
}
bool HasSmartAI(int kind) {
    return kind != INFINITY_XO && kind != MEMORY && kind != NUMERICAL;
}
BoardPtr MakeBoard(int kind) {
    switch(kind) {
    case FOUR4:return std::make_shared<FourByFourBoard>();
    case FIVE5:return std::make_shared<XOBoard55>();
    case DIAMOND:return std::make_shared<DiamondBoard>();
    case CONNECT4:return std::make_shared<FourInRowBoard>();
    case INFINITY_XO:return std::make_shared<InfinityXOBoard>();
    case MEMORY:return std::make_shared<MemoryBoard>();
    case MISERE:return std::make_shared<misereboard>();
    case PYRAMID:return std::make_shared<PyramidBoard>();
    case SUS:return std::make_shared<SUSBoard>();
    case WORD_GAME:return std::make_shared<WordBoard>();
    default:return std::make_shared<XOBoard>();
    }
}
// Word games need a random letter, not the player's fixed symbol.
class WindowWordRandom : public bgf::Player<char> {
    std::mt19937 rng{std::random_device{}()};
public:
    WindowWordRandom(std::string name,char symbol):Player(name,symbol,bgf::PlayerType::RANDOM) {}
    std::optional<bgf::Move<char>> choose_move() override {
        auto moves=get_board_ptr()->get_valid_moves(' ');
        if(moves.empty()) return std::nullopt;
        auto m=moves[std::uniform_int_distribution<int>(0,static_cast<int>(moves.size())-1)(rng)];
        return bgf::Move<char>(m.get_x(),m.get_y(),static_cast<char>('A'+std::uniform_int_distribution<int>(0,25)(rng)));
    }
};
PlayerPtr MakePlayer(int kind,int type,const std::string& name,char symbol) {
    if(type==2 && HasSmartAI(kind)) {
        switch(kind) {
        case XO:return std::make_shared<XOMinimaxPlayer>(name,symbol);
        case FIVE5:return std::make_shared<XOMinimaxPlayer55>(name,symbol);
        case MISERE:return std::make_shared<XOMinimaxPlayer>(name,symbol);
        case WORD_GAME:return std::make_shared<WordMinimaxPlayer>(name,symbol);
        case FOUR4:return std::make_shared<FourByFourSmartAI>(name,symbol,4);
        case DIAMOND:return std::make_shared<DiamondAIPlayer>(name,symbol);
        case CONNECT4:return std::make_shared<FourInRowMinimaxPlayer>(name,symbol);
        case PYRAMID:return std::make_shared<PyramidSmartAI>(name,symbol);
        case SUS:return std::make_shared<SUSMinimaxPlayer>(name,symbol);
        }
    }
    if(type!=0) {
        if(kind==WORD_GAME) return std::make_shared<WindowWordRandom>(name,symbol);
        return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
    }
    return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
}
void RefreshTypes() {
    for(HWND combo:types) {
        int old=Selection(combo);
        SendMessageA(combo,CB_RESETCONTENT,0,0);
        Add(combo,"Human"); Add(combo,"Random Computer");
        if(HasSmartAI(Selection(gameList))) Add(combo,"Smart AI");
        Select(combo,old>=0 && old<(HasSmartAI(Selection(gameList))?3:2)?old:0);
    }
}
void ShowMenu(HWND hwnd) {
    Clear(hwnd);
    HWND heading=Control(hwnd,"STATIC","Board Games",0,25,18,500,38);
    SendMessageA(heading,WM_SETFONT,reinterpret_cast<WPARAM>(titleFont),TRUE);
    Control(hwnd,"STATIC","Choose a game and configure your players.",0,25,60,500,25);
    // Keep the existing combo as the selection model; cards are its visible UI.
    gameList=Control(hwnd,"COMBOBOX","",CBS_DROPDOWNLIST,25,90,500,200,GAME_LIST);
    ShowWindow(gameList,SW_HIDE);
    for(auto name:names) Add(gameList,name);
    Select(gameList,selectedGame);
    for(int i=0;i<12;++i)
        gameCards[i]=Control(hwnd,"BUTTON",names[i],0,25+(i%3)*170,96+(i/3)*55,160,47,GAME_CARD+i);
    for(int i=0;i<2;++i) {
        int y=335+i*82;
        Control(hwnd,"STATIC",i==0?"PLAYER 1":"PLAYER 2",0,25,y,500,22);
        playerNames[i]=Control(hwnd,"EDIT",i==0?"Player 1":"Player 2",WS_BORDER|ES_AUTOHSCROLL,25,y+26,240,30);
        types[i]=Control(hwnd,"COMBOBOX","",CBS_DROPDOWNLIST,280,y+26,245,150,TYPE1+i);
    }
    RefreshTypes();
    Control(hwnd,"BUTTON","Start Game",0,25,510,500,48,START);
    Control(hwnd,"STATIC","Smart AI is unavailable in Infinity, Memory and Numerical XO.",0,25,575,500,44);
    InvalidateRect(hwnd,nullptr,TRUE);
}
bool HumanTurn() {
    if(numericalGame) return numericalGame->get_status()==bgf::GameStatus::IN_PROGRESS && numericalGame->get_current_player().get_type()==bgf::PlayerType::HUMAN;
    return game && game->get_status()==bgf::GameStatus::IN_PROGRESS && game->get_current_player().get_type()==bgf::PlayerType::HUMAN; }
void UpdateScreen(HWND hwnd) {
    KillTimer(hwnd,AI_TIMER);
    if(numericalGame) {
        const auto& engine=*numericalGame;
        auto board=engine.get_board().get_display_matrix();
        bool over=engine.get_status()!=bgf::GameStatus::IN_PROGRESS;
        for(int r=0;r<rows;++r) for(int c=0;c<cols;++c) {
            int n=board[r][c];
            std::string label=(n>=1 && n<=9)?std::to_string(n):" ";
            SetWindowTextA(cells[r][c],label.c_str());
            EnableWindow(cells[r][c],!over);
        }
        SendMessageA(letterList,CB_RESETCONTENT,0,0);
        EnableWindow(letterList,HumanTurn());
        if(over) {
            auto text=engine.get_status_message();
            SetWindowTextA(statusText,text.c_str());
            MessageBoxA(hwnd,text.c_str(),"Game Over",MB_OK);
            return;
        }
        const auto& player=engine.get_current_player();
        bool odd=player.get_symbol()=='O';
        for(int n=odd?1:2;n<=9;n+=2) {
            bool used=false;
            for(const auto& row:board) for(int value:row) if(value==n) used=true;
            if(!used) Add(letterList,std::to_string(n).c_str());
        }
        Select(letterList,0);
        std::string text="Turn: "+player.get_name()+(odd?" (Odd)":" (Even)");
        if(!HumanTurn()) text+=" - Computer playing";
        SetWindowTextA(statusText,text.c_str());
        if(!HumanTurn()) SetTimer(hwnd,AI_TIMER,250,nullptr);
        return;
    }
    auto board=game->get_board().get_display_matrix();
    bool over=game->get_status()!=bgf::GameStatus::IN_PROGRESS;
    for(int r=0;r<rows;++r) for(int c=0;c<cols;++c) {
        if(!cells[r][c]) continue;
        char label[]={board[r][c],'\0'};
        SetWindowTextA(cells[r][c],label);
        SendMessageA(cells[r][c],BM_SETSTATE,r==fromRow && c==fromCol,0);
        EnableWindow(cells[r][c],!over);
    }
    if(selectedGame==WORD_GAME) EnableWindow(letterList,HumanTurn());
    if(over) {
        auto text=game->get_status_message();
        SetWindowTextA(statusText,text.c_str());
        MessageBoxA(hwnd,text.c_str(),"Game Over",MB_OK);
        return;
    }
    auto& p=game->get_current_player();
    std::string text="Turn: "+p.get_name();
    if(selectedGame!=WORD_GAME) text+=" ("+std::string(1,p.get_symbol())+")";
    if(!HumanTurn()) text+=" - Computer playing";
    else if(selectedGame==FOUR4) text+=fromRow<0?" - Select your piece":" - Select destination";
    SetWindowTextA(statusText,text.c_str());
    if(!HumanTurn()) SetTimer(hwnd,AI_TIMER,250,nullptr);
}
void StartGame(HWND hwnd) {
    if(selectedGame==WORD_GAME && !std::ifstream("dic.txt")) {
        MessageBoxA(hwnd,"Put dic.txt in the working directory.","Dictionary missing",MB_OK|MB_ICONWARNING); return;
    }
    Clear(hwnd);
    if(selectedGame==NUMERICAL) {
        auto board=std::make_shared<NumericalTicTacToeBoard>();
        rows=board->get_rows(); cols=board->get_columns();
        auto makePlayer=[&](int i,int symbol)->std::shared_ptr<bgf::Player<int>> {
            if(savedTypes[i]==1) return std::make_shared<bgf::RandomPlayer<int>>(savedNames[i],symbol);
            return std::make_shared<bgf::Player<int>>(savedNames[i],symbol,bgf::PlayerType::HUMAN);
        };
        numericalGame=std::make_unique<bgf::GameEngine<int>>(board,std::array{makePlayer(0,'O'),makePlayer(1,'E')},nullptr);
    } else {
    auto board=MakeBoard(selectedGame);
    rows=board->get_rows(); cols=board->get_columns();
    char a=selectedGame==SUS?'S':selectedGame==WORD_GAME?'1':'X';
    char b=selectedGame==SUS?'U':selectedGame==WORD_GAME?'2':'O';
    auto p1=MakePlayer(selectedGame,savedTypes[0],savedNames[0],a);
    auto p2=MakePlayer(selectedGame,savedTypes[1],savedNames[1],b);
    game=std::make_unique<bgf::GameEngine<char>>(board,std::array{p1,p2},nullptr);
    }
    Control(hwnd,"BUTTON","Game Menu",0,20,15,150,35,BACK);
    Control(hwnd,"BUTTON","Restart",0,380,15,150,35,RESTART);
    HWND heading=Control(hwnd,"STATIC",names[selectedGame],SS_CENTER,20,55,510,34);
    SendMessageA(heading,WM_SETFONT,reinterpret_cast<WPARAM>(titleFont),TRUE);
    statusText=Control(hwnd,"STATIC","",SS_CENTER,10,92,530,30);
    int top=135;
    if(selectedGame==WORD_GAME || selectedGame==NUMERICAL) {
        Control(hwnd,"STATIC",selectedGame==NUMERICAL?"Choose number:":"Choose letter:",0,125,125,120,25);
        letterList=Control(hwnd,"COMBOBOX","",CBS_DROPDOWNLIST|WS_VSCROLL,250,123,160,250,LETTER);
        if(selectedGame==WORD_GAME) for(char ch='A';ch<='Z';++ch) { char s[]={ch,0}; Add(letterList,s); }
        Select(letterList,0); top=165;
    }
    int size=std::min(100,std::min(510/cols,420/rows));
    int left=(550-cols*size)/2;
    for(int r=0;r<rows;++r) for(int c=0;c<cols;++c) {
        if(selectedGame==PYRAMID && (c<2-r || c>2+r)) continue;
        cells[r][c]=Control(hwnd,"BUTTON","",BS_PUSHBUTTON,left+c*size,top+r*size,size-5,size-5,CELL+r*cols+c);
        SendMessageA(cells[r][c],WM_SETFONT,reinterpret_cast<WPARAM>(bigFont),TRUE);
    }
    InvalidateRect(hwnd,nullptr,TRUE);
    UpdateScreen(hwnd);
}
void ClickCell(HWND hwnd,int r,int c) {
    if(!HumanTurn()) return;
    if(numericalGame) {
        int index=Selection(letterList);
        if(index<0) return;
        char number[8]={};
        SendMessageA(letterList,CB_GETLBTEXT,index,reinterpret_cast<LPARAM>(number));
        if(number[0]>='1' && number[0]<='9' && numericalGame->submit_move(bgf::Move<int>(r,c,number[0]-'0'))) UpdateScreen(hwnd);
        return;
    }
    char symbol=game->get_current_player().get_symbol();
    if(selectedGame==FOUR4) {
        if(game->get_board().get_cell(r,c)==symbol) {
            fromRow=r; fromCol=c; UpdateScreen(hwnd); return;
        }
        if(fromRow<0) return;
        if(!game->submit_move(bgf::Move<char>(r,c,symbol,fromRow,fromCol))) return;
        fromRow=fromCol=-1;
    } else {
        if(selectedGame==WORD_GAME) symbol=static_cast<char>('A'+Selection(letterList));
        if(!game->submit_move(bgf::Move<char>(selectedGame==CONNECT4?0:r,c,symbol))) return;
    }
    UpdateScreen(hwnd);
}
LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam) {
    switch(msg) {
    case WM_CREATE:
        backgroundBrush=CreateSolidBrush(BG); fieldBrush=CreateSolidBrush(RGB(255,255,255));
        bigFont=Font(42,FW_BOLD); uiFont=Font(16,FW_NORMAL); titleFont=Font(28,FW_BOLD);
        ShowMenu(hwnd); return 0;
    case WM_ERASEBKGND: {
        RECT r; GetClientRect(hwnd,&r); FillRect(reinterpret_cast<HDC>(wParam),&r,backgroundBrush); return 1;
    }
    case WM_CTLCOLORSTATIC: {
        HDC dc=reinterpret_cast<HDC>(wParam); SetTextColor(dc,TEXT); SetBkColor(dc,BG);
        return reinterpret_cast<LRESULT>(backgroundBrush);
    }
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: {
        HDC dc=reinterpret_cast<HDC>(wParam); SetTextColor(dc,RGB(16,24,39)); SetBkColor(dc,RGB(255,255,255));
        return reinterpret_cast<LRESULT>(fieldBrush);
    }
    case WM_DRAWITEM: {
        auto* d=reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if(d->CtlType!=ODT_BUTTON) break;
        int id=static_cast<int>(d->CtlID); RECT r=d->rcItem;
        FillRect(d->hDC,&r,backgroundBrush);
        bool cell=id>=CELL && id<CELL+42;
        bool card=id>=GAME_CARD && id<GAME_CARD+12;
        bool chosen=card && id-GAME_CARD==Selection(gameList);
        bool origin=cell && cols>0 && (id-CELL)/cols==fromRow && (id-CELL)%cols==fromCol;
        COLORREF fill=(id==START || chosen)?RGB(37,99,235):TILE;
        if(origin) fill=RGB(29,78,135);
        if(d->hwndItem==hoverButton && !(d->itemState&ODS_DISABLED)) fill=(chosen||id==START)?RGB(59,130,246):RGB(51,65,85);
        if(d->itemState&ODS_SELECTED) fill=RGB(30,64,175);
        HBRUSH brush=CreateSolidBrush(fill); HPEN pen=CreatePen(PS_SOLID,1,origin?BLUE:fill);
        auto oldBrush=SelectObject(d->hDC,brush); auto oldPen=SelectObject(d->hDC,pen);
        RoundRect(d->hDC,r.left,r.top,r.right,r.bottom,12,12);
        SelectObject(d->hDC,oldBrush); SelectObject(d->hDC,oldPen); DeleteObject(brush); DeleteObject(pen);
        char label[160]={}; GetWindowTextA(d->hwndItem,label,160);
        COLORREF ink=TEXT;
        if(cell) {
            if(selectedGame==NUMERICAL && label[0]>='1' && label[0]<='9') ink=((label[0]-'0')%2)?BLUE:ORANGE;
            else if(selectedGame!=WORD_GAME && (label[0]=='X'||label[0]=='S')) ink=BLUE;
            else if(selectedGame!=WORD_GAME && (label[0]=='O'||label[0]=='U')) ink=ORANGE;
        }
        SetBkMode(d->hDC,TRANSPARENT); SetTextColor(d->hDC,ink);
        auto oldFont=SelectObject(d->hDC,cell?bigFont:uiFont);
        DrawTextA(d->hDC,label,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
        SelectObject(d->hDC,oldFont);
        if(d->itemState&ODS_FOCUS) { InflateRect(&r,-4,-4); DrawFocusRect(d->hDC,&r); }
        return TRUE;
    }
    case WM_COMMAND: {
        int id=LOWORD(wParam);
        if(!ActiveGame() && id>=GAME_CARD && id<GAME_CARD+12 && HIWORD(wParam)==BN_CLICKED) {
            Select(gameList,id-GAME_CARD); RefreshTypes();
            for(HWND card:gameCards) if(card) InvalidateRect(card,nullptr,FALSE);
        } else if(!ActiveGame() && id==GAME_LIST && HIWORD(wParam)==CBN_SELCHANGE) RefreshTypes();
        else if(!ActiveGame() && id==START) {
            selectedGame=Selection(gameList);
            for(int i=0;i<2;++i) {
                char name[128]={}; GetWindowTextA(playerNames[i],name,128);
                savedNames[i]=name[0]?name:(i==0?"Player 1":"Player 2");
                savedTypes[i]=Selection(types[i]);
            }
            StartGame(hwnd);
        } else if(ActiveGame() && id==BACK) ShowMenu(hwnd);
        else if(ActiveGame() && id==RESTART) StartGame(hwnd);
        else if(ActiveGame() && id>=CELL && id<CELL+rows*cols && HIWORD(wParam)==BN_CLICKED) ClickCell(hwnd,(id-CELL)/cols,(id-CELL)%cols);
        return 0;
    }
    case WM_TIMER:
        if(wParam==AI_TIMER && ActiveGame() && !HumanTurn() && (numericalGame?numericalGame->get_status():game->get_status())==bgf::GameStatus::IN_PROGRESS) {
            KillTimer(hwnd,AI_TIMER);
            if(numericalGame?numericalGame->step_ai():game->step_ai()) UpdateScreen(hwnd);
            else SetWindowTextA(statusText,"Computer has no valid move. Restart or return to menu.");
        }
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd,AI_TIMER); game.reset(); numericalGame.reset(); DeleteObject(bigFont); DeleteObject(uiFont); DeleteObject(titleFont); DeleteObject(backgroundBrush); DeleteObject(fieldBrush); PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(hwnd,msg,wParam,lParam);
}
} // namespace

int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int show) {
    WNDCLASSA wc={}; wc.lpfnWndProc=WindowProc; wc.hInstance=instance;
    wc.lpszClassName="AllBoardGames"; wc.hbrBackground=nullptr;
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    if(!RegisterClassA(&wc)) return 1;
    DWORD style=WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX;
    RECT rect={0,0,550,635}; AdjustWindowRect(&rect,style,FALSE);
    HWND hwnd=CreateWindowA(wc.lpszClassName,"Board Games",style,CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,nullptr,nullptr,instance,nullptr);
    if(!hwnd) return 1;
    ShowWindow(hwnd,show);
    MSG msg; while(GetMessageA(&msg,nullptr,0,0)>0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
    return 0;
}
