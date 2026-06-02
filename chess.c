#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<ctype.h>
#include<string.h>
#include<time.h>
#include<raylib.h>
#define min(a,b) ((a<b)?a:b)
#define max(a,b) ((a>b)?a:b)

int turn=1,ismovedk=0,ismovedK=0,ismovedR1=0,ismovedR2=0,ismovedr1=0,ismovedr2=0;
int ischeck(int row, int col, char chessboard[8][8]);


int Colnum(char r){
    switch(tolower(r)){
        case 'a': return 0;
        case 'b': return 1;
        case 'c': return 2;
        case 'd': return 3;
        case 'e': return 4;
        case 'f': return 5;
        case 'g': return 6;
        case 'h': return 7;
        default: return -1;
    }
}

int Rownum(char r){
    switch(r){
        case '1': return 7;
        case '2': return 6;
        case '3': return 5;
        case '4': return 4;
        case '5': return 3;
        case '6': return 2;
        case '7': return 1;
        case '8': return 0;
        default: return -1;
    }
}

int piececolour(char c){
    if(isupper(c)) return 1;
    else if(islower(c)) return -1;
    return 0;
}

int move(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8],int issimulation){
    if(!issimulation){
        if(chessboard[fromRow][fromCol]=='K') ismovedK=1;
        if(chessboard[fromRow][fromCol]=='k') ismovedk=1;
        if(chessboard[fromRow][fromCol]=='R'&&fromRow==7&&fromCol==0) ismovedR1=1;
        if(chessboard[fromRow][fromCol]=='R'&&fromRow==7&&fromCol==7) ismovedR2=1;
        if(chessboard[fromRow][fromCol]=='r'&&fromRow==0&&fromCol==0) ismovedr1=1;
        if(chessboard[fromRow][fromCol]=='r'&&fromRow==0&&fromCol==7) ismovedr2=1;
    }
    if((chessboard[fromRow][fromCol]=='P'&&toRow==0)||
       (chessboard[fromRow][fromCol]=='p'&&toRow==7)){
     if(issimulation){
        if(chessboard[fromRow][fromCol]=='P'){
            chessboard[toRow][toCol]='Q';
        }else{
            chessboard[toRow][toCol]='q';
        }
     }else{
        /* Blocking promotion picker – hijacks the existing window until
           the player clicks one of the four squares.  No new window needed. */
        char choices[4]       = {'Q','R','B','N'};
        const char *names[4]  = {"Queen","Rook","Bishop","Knight"};
        Color pc = (piececolour(chessboard[fromRow][fromCol])==1) ? BLUE : BLACK;
        char prom = 0;
        
        // 1. WAIT FOR MOUSE RELEASE
        // call BeginDrawing/EndDrawing so Raylib updates the mouse state
        while(IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !WindowShouldClose()){
            BeginDrawing();
            ClearBackground(DARKGRAY);
            // Optional: A little hint so the screen isn't just blank while holding the click
            DrawText("Release mouse to choose promotion...", 
                     (800 - MeasureText("Release mouse to choose promotion...", 24)) / 2, 
                     400, 24, LIGHTGRAY);
            EndDrawing();
        }

        // 2. PROMOTION MENU
        while(!prom && !WindowShouldClose()){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                int i = GetMouseX() / 200;          /* 4 columns × 200 px */
                if(i >= 0 && i < 4){
                    prom = choices[i];
                    if(piececolour(chessboard[fromRow][fromCol])==-1)
                        prom = tolower(prom);
                }
            }
            
            BeginDrawing();
            ClearBackground(DARKGRAY);
            DrawText("Promote pawn to:",
                     (800 - MeasureText("Promote pawn to:", 36)) / 2,
                     120, 36, WHITE);
            
            for(int i = 0; i < 4; i++){
                DrawRectangle(i*200, 0, 200, 800,
                              (i%2==0) ? LIGHTGRAY : GRAY);
                char ps[2] = {choices[i], '\0'};
                DrawText(ps,
                         i*200 + (200 - MeasureText(ps, 120)) / 2,
                         220, 120, pc);
                DrawText(names[i],
                         i*200 + (200 - MeasureText(names[i], 26)) / 2,
                         370, 26, pc);
            }
            EndDrawing();
        }
        chessboard[toRow][toCol] = prom;
     }
    }else if(fromRow==7&&toRow==7&&fromCol==4&&chessboard[fromRow][fromCol]=='K'){
        if(toCol==6){
            chessboard[toRow][toCol]='K';
            chessboard[7][5]='R';
            chessboard[7][7]='-';
        }else if(toCol==2){
            chessboard[toRow][toCol]='K';
            chessboard[7][3]='R';
            chessboard[7][0]='-';
        }else{
            chessboard[toRow][toCol]=chessboard[fromRow][fromCol];
         }
        

    }else if(fromRow==0&&toRow==0&&fromCol==4&&chessboard[fromRow][fromCol]=='k'){
        if(toCol==6){
            chessboard[toRow][toCol]='k';
            chessboard[0][5]='r';
            chessboard[0][7]='-';
        }else if(toCol==2){
            chessboard[toRow][toCol]='k';
            chessboard[0][3]='r';
            chessboard[0][0]='-';
        }else{
            chessboard[toRow][toCol]=chessboard[fromRow][fromCol];
        }
    }else{
        chessboard[toRow][toCol]=chessboard[fromRow][fromCol];
    }
    
    

    chessboard[fromRow][fromCol]='-';

    return 0;
}

int isvalidr(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    if(((fromRow==toRow)||(fromCol==toCol)) &&
       piececolour(chessboard[fromRow][fromCol])!=piececolour(chessboard[toRow][toCol])){

        if(fromRow==toRow){

            for(int i=min(fromCol,toCol)+1;i<max(fromCol,toCol);i++){
                if(chessboard[fromRow][i]!='-') return 0;
            }
        }
        else{

            for(int i=min(fromRow,toRow)+1;i<max(fromRow,toRow);i++){
                if(chessboard[i][fromCol]!='-') return 0;
            }
        }

        return 1;
    }

    return 0;
}

int isvalidp(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    int dir=piececolour(chessboard[fromRow][fromCol]);

    if(fromCol==toCol){

        if((fromRow-toRow)==dir &&
           chessboard[toRow][toCol]=='-'){
            return 1;
        }

        if(dir==1 && fromRow==6 &&
           fromRow-toRow==2 &&
           chessboard[5][fromCol]=='-' &&
           chessboard[4][fromCol]=='-'){
            return 1;
        }

        if(dir==-1 && fromRow==1 &&
           fromRow-toRow==-2 &&
           chessboard[2][fromCol]=='-' &&
           chessboard[3][fromCol]=='-'){
            return 1;
        }
    }

    else if(abs(fromCol-toCol)==1 &&
            (fromRow-toRow)==dir){

        if(piececolour(chessboard[toRow][toCol])==-dir){
            return 1;
        }
    }

    return 0;
}

int isvalidb(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    int rowDIR=(toRow>fromRow)?1:-1;
    int colDIR=(toCol>fromCol)?1:-1;

    if(abs(fromRow-toRow)==abs(fromCol-toCol) &&
       piececolour(chessboard[fromRow][fromCol])!=piececolour(chessboard[toRow][toCol])){

        for(int i=1;i<abs(fromRow-toRow);i++){

            if(chessboard[fromRow+i*rowDIR][fromCol+i*colDIR]!='-'){
                return 0;
            }
        }

        return 1;
    }

    return 0;
}

int isvalidq(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){
    return isvalidr(fromRow,fromCol,toRow,toCol,chessboard) ||
           isvalidb(fromRow,fromCol,toRow,toCol,chessboard);
}

int isvalidn(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    if(((abs(fromRow-toRow)==1)&&(abs(fromCol-toCol)==2))||
       ((abs(fromRow-toRow)==2)&&(abs(fromCol-toCol)==1))){

        if(piececolour(chessboard[fromRow][fromCol])!=piececolour(chessboard[toRow][toCol])){
            return 1;
        }
    }

    return 0;
}

int isvalidk(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    if(abs(fromRow-toRow)<=1 && abs(fromCol-toCol)<=1 &&
       piececolour(chessboard[fromRow][fromCol])!=piececolour(chessboard[toRow][toCol])){
     for(int i=-1;i<=1;i++){
        for(int j=-1;j<=1;j++){
           
           if(toRow+i==fromRow && toCol+j==fromCol){
                continue;
            }
           
            if(toRow+i>=0&&toRow+i<8&&toCol+j>=0&&toCol+j<8){
                if(chessboard[toRow+i][toCol+j]=='k' || chessboard[toRow+i][toCol+j]=='K'){
                    return 0;
                }
            }
        }
     }
        return 1;
    }else if(fromRow==7&&toRow==7&&fromCol==4&&chessboard[fromRow][fromCol]=='K'&&ismovedK==0){
        if(toCol==6&&chessboard[7][5]=='-'&&chessboard[7][6]=='-'&&ismovedR2==0&&!ischeck(7,4,chessboard)&&!ischeck(7,5,chessboard)&&!ischeck(7,6,chessboard)&&chessboard[7][7]=='R'){
            return 1;
        }else if(toCol==2&&chessboard[7][3]=='-'&&chessboard[7][2]=='-'&&chessboard[7][1]=='-'&&ismovedR1==0&&!ischeck(7,4,chessboard)&&!ischeck(7,3,chessboard)&&!ischeck(7,2,chessboard)&&chessboard[7][0]=='R'){
            return 1;
        }
    }else if(fromRow==0&&toRow==0&&fromCol==4&&chessboard[fromRow][fromCol]=='k'&&ismovedk==0){
        if(toCol==6&&chessboard[0][5]=='-'&&chessboard[0][6]=='-'&&ismovedr2==0&&!ischeck(0,4,chessboard)&&!ischeck(0,5,chessboard)&&!ischeck(0,6,chessboard)&&chessboard[0][7]=='r'){
            return 1;
        }else if(toCol==2&&chessboard[0][3]=='-'&&chessboard[0][2]=='-'&&chessboard[0][1]=='-'&&ismovedr1==0&&!ischeck(0,4,chessboard)&&!ischeck(0,3,chessboard)&&!ischeck(0,2,chessboard)&&chessboard[0][0]=='r'){
            return 1;
        }
    }

    return 0;
}


int isvalid(int fromRow,int fromCol,int toRow,int toCol,char chessboard[8][8]){

    switch(chessboard[fromRow][fromCol]){

        case 'p':
        case 'P':
            return isvalidp(fromRow,fromCol,toRow,toCol,chessboard);

        case 'r':
        case 'R':
            return isvalidr(fromRow,fromCol,toRow,toCol,chessboard);

        case 'n':
        case 'N':
            return isvalidn(fromRow,fromCol,toRow,toCol,chessboard);

        case 'b':
        case 'B':
            return isvalidb(fromRow,fromCol,toRow,toCol,chessboard);

        case 'q':
        case 'Q':
            return isvalidq(fromRow,fromCol,toRow,toCol,chessboard);

        case 'k':
        case 'K':
            return isvalidk(fromRow,fromCol,toRow,toCol,chessboard)&&chessboard[toRow][toCol]!='k'&&chessboard[toRow][toCol]!='K';
    }

    return 0;
}

int ischeck(int row,int col,char chessboard[8][8]){

    int kingcolour=piececolour(chessboard[row][col]);

    for(int i=0;i<8;i++){

        for(int j=0;j<8;j++){

            if(piececolour(chessboard[i][j])==-kingcolour){

                if(isvalid(i,j,row,col,chessboard)){
                    return 1;
                }
            }
        }
    }

    return 0;
}







int attemptMove(int fr,int fc,int tr,int tc,char chessboard[8][8])
{
    char copyboard[8][8];
    if(fr==-1||fc==-1||tr==-1||tc==-1){
        return 0;
    }
    if((turn==1 && piececolour(chessboard[fr][fc])!=1)||
       (turn==0 && piececolour(chessboard[fr][fc])!=-1))
    {
        return 0;
    }

    if(!isvalid(fr,fc,tr,tc,chessboard))
    {
        return 0;
    }

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            copyboard[i][j]=chessboard[i][j];
        }
    }

    move(fr,fc,tr,tc,copyboard,1);

    int kr=-1,kc=-1;

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){

            if((turn==1 && copyboard[i][j]=='K')||
               (turn==0 && copyboard[i][j]=='k'))
            {
                kr=i;
                kc=j;
            }
        }
    }

    if(kr!=-1 && ischeck(kr,kc,copyboard))
    {
        return 0;
    }

    move(fr,fc,tr,tc,chessboard,0);

    turn=!turn;

    return 1;
}







int isstalemate(char chessboard[8][8]){

    int kr=-1,kc=-1;
    char copyboard[8][8];

    
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){

            if(turn==1 && chessboard[i][j]=='K'){
                kr=i;
                kc=j;
            }

            else if(turn==0 && chessboard[i][j]=='k'){
                kr=i;
                kc=j;
            }
        }
    }

    
    if(kr != -1 && ischeck(kr,kc,chessboard)){
        return 0;
    }

    
    for(int i=0;i<8;i++){

        for(int j=0;j<8;j++){

            if(piececolour(chessboard[i][j])==((turn)?1:-1)){

                for(int r=0;r<8;r++){

                    for(int c=0;c<8;c++){

                        if(isvalid(i,j,r,c,chessboard)){

                            
                            for(int x=0;x<8;x++){
                                for(int y=0;y<8;y++){
                                    copyboard[x][y]=chessboard[x][y];
                                }
                            }

                            move(i,j,r,c,copyboard,1);

                            int kingr=-1, kingc=-1;

                            
                            for(int x=0;x<8;x++){
                                for(int y=0;y<8;y++){

                                    if(turn==1 && copyboard[x][y]=='K'){
                                        kingr=x;
                                        kingc=y;
                                    }

                                    else if(turn==0 && copyboard[x][y]=='k'){
                                        kingr=x;
                                        kingc=y;
                                    }
                                }
                            }

                            
                            if(kingr != -1 && !ischeck(kingr,kingc,copyboard)){
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }

    
    return 1;
}


int ischeckmate(char chessboard[8][8]){
    int kr = -1, kc = -1;
    char copyboard[8][8];

    
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            if(turn==1 && chessboard[i][j]=='K'){
                kr=i; kc=j;
            }
            else if(turn==0 && chessboard[i][j]=='k'){
                kr=i; kc=j;
            }
        }
    }

    
    if(kr != -1 && !ischeck(kr, kc, chessboard)){
        return 0;
    }

    
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            
            if(piececolour(chessboard[i][j]) == (turn == 1 ? 1 : -1)){
                
                for(int r=0; r<8; r++){
                    for(int c=0; c<8; c++){
                        
                        if(isvalid(i, j, r, c, chessboard)){
                            
                            
                            for(int x=0; x<8; x++){
                                for(int y=0; y<8; y++){
                                    copyboard[x][y] = chessboard[x][y];
                                }
                            }

                            move(i, j, r, c, copyboard, 1);

                            int kingr = -1, kingc = -1;

                            
                            for(int x=0; x<8; x++){
                                for(int y=0; y<8; y++){
                                    if(turn==1 && copyboard[x][y]=='K'){
                                        kingr=x; kingc=y;
                                    }
                                    else if(turn==0 && copyboard[x][y]=='k'){
                                        kingr=x; kingc=y;
                                    }
                                }
                            }

                            
                            if(kingr != -1 && !ischeck(kingr, kingc, copyboard)){
                                return 0; 
                            }
                        }
                    }
                }
                
            }
        }
    }

    
    return 1;
}




int main() {
    // 1. Raylib Initialization
    const int screenWidth = 800;
    const int screenHeight = 800;
    const int squareSize = 100;
    
    InitWindow(screenWidth, screenHeight, "Raylib Chess Engine");
    SetTargetFPS(144);

    char chessboard[8][8] = {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {'-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-'},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };

    int selectedRow = -1;
    int selectedCol = -1;

    while (!WindowShouldClose()) {
        
        // --- UPDATE LOGIC ---
        if (!isstalemate(chessboard) && !ischeckmate(chessboard)) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                // Get raw click coordinates
                int rawCol = GetMouseX() / squareSize;
                int rawRow = GetMouseY() / squareSize;

                // Adjust for the perspective flip
                int clickedRow = (turn == 1) ? rawRow : (7 - rawRow);
                int clickedCol = (turn == 1) ? rawCol : (7 - rawCol);

                if (clickedRow >= 0 && clickedRow < 8 && clickedCol >= 0 && clickedCol < 8) {
                    if (selectedRow == -1) {
                        char clickedPiece = chessboard[clickedRow][clickedCol];
                        if (clickedPiece != '-' && 
                           ((turn == 1 && piececolour(clickedPiece) == 1) || 
                            (turn == 0 && piececolour(clickedPiece) == -1))) {
                            selectedRow = clickedRow;
                            selectedCol = clickedCol;
                        }
                    } else {
                        attemptMove(selectedRow, selectedCol, clickedRow, clickedCol, chessboard);
                        selectedRow = -1;
                        selectedCol = -1;
                    }
                }
               
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                selectedRow = -1;
                selectedCol = -1;
            }
        }

        // --- DRAWING LOGIC ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                // Flip indices for drawing
                int drawR = (turn == 1) ? r : (7 - r);
                int drawC = (turn == 1) ? c : (7 - c);

                Color squareColor = ((r + c) % 2 == 0) ? LIGHTGRAY : GRAY;

                // Highlight using the logical coordinates
                if (drawR == selectedRow && drawC == selectedCol) {
                    squareColor = YELLOW;
                }

                DrawRectangle(c * squareSize, r * squareSize, squareSize, squareSize, squareColor);

                if (chessboard[drawR][drawC] != '-') {
                    char pieceStr[2] = {chessboard[drawR][drawC], '\0'};
                    Color pieceColor = isupper(chessboard[drawR][drawC]) ? BLUE : BLACK;
                    DrawText(pieceStr, (c * squareSize) + 30, (r * squareSize) + 20, 60, pieceColor);
                }
               if (selectedRow != -1 && isvalid(selectedRow, selectedCol, drawR, drawC, chessboard)) {
                 DrawRectangle(c * squareSize + 10, r * squareSize + 10, squareSize - 20, squareSize - 20, Fade(GREEN, 0.5f));
                }
                if(chessboard[drawR][drawC]=='k' || chessboard[drawR][drawC]=='K'){
                    if(ischeck(drawR, drawC, chessboard)){
                        DrawRectangle(c * squareSize + 10, r * squareSize + 10, squareSize - 20, squareSize - 20, Fade(RED, 0.5f));
                    }
                }
            }
        }

        if (ischeckmate(chessboard)) {
            DrawRectangle(0, 350, 800, 100, Fade(BLACK, 0.8f));
            DrawText("CHECKMATE", 230, 375, 50, RED);
        } else if (isstalemate(chessboard)) {
            DrawRectangle(0, 350, 800, 100, Fade(BLACK, 0.8f));
            DrawText("STALEMATE", 240, 375, 50, ORANGE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}