#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include <iostream>
enum Scene
{
    HOME,
    GAME,
    CLEAR,
    GAMEOVER
};


void drawText(
    SDL_Renderer* renderer,
    TTF_Font* font,
    const char* text,
    int x,
    int y
)
{
    SDL_Color color =
    {
        255,
        255,
        255,
        255
    };


    SDL_Surface* surface =
        TTF_RenderUTF8_Blended(
            font,
            text,
            color
        );


    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(
            renderer,
            surface
        );


    SDL_Rect rect =
    {
        x,
        y,
        surface->w,
        surface->h
    };


    SDL_RenderCopy(
        renderer,
        texture,
        NULL,
        &rect
    );


    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}


int main(int argc,char* argv[])
{

    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();


    SDL_Window* window =
        SDL_CreateWindow(
            "Monkey Fight",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            800,
            600,
            0
        );


    SDL_Renderer* renderer =
        SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_ACCELERATED
        );



    //画像

    SDL_Texture* background =
        IMG_LoadTexture(
            renderer,
            "fig/back.webp"
        );


    SDL_Texture* player =
        IMG_LoadTexture(
            renderer,
            "fig/2.png"
        );


    SDL_Texture* goal =
        IMG_LoadTexture(
            renderer,
            "fig/takara.png"
        );


    SDL_Texture* barrel =
        IMG_LoadTexture(
            renderer,
            "fig/taru.png"
        );

    TTF_Font* font =
        TTF_OpenFont(
            "C:/Windows/Fonts/meiryo.ttc",
            60
        );


    if(font == NULL)
    {
        std::cout
        << "font error\n";
    }


    //背景

    SDL_Rect bgRect =
    {
        0,0,800,600
    };



    //プレイヤー

    SDL_Rect playerRect =
    {
        100,
        500,
        50,
        50
    };



    //ゴール

    SDL_Rect goalRect =
    {
        680,
        180,
        60,
        60
    };



    //樽

    SDL_Rect barrelRect =
    {
        200,
        500,
        50,
        50
    };


    int barrelSpeed = 2;



    //足場

    SDL_Rect floors[] =
    {

        //一番下
        {0,550,800,50},


        //2段目

        {150,420,500,40},


        //3段目

        {230,290,400,40}

    };


    int floorCount = 3;



    float velocityY=0;

    bool jump=false;



    Scene scene=HOME;


    bool running=true;


    while(running)
    {


        SDL_Event event;


        while(SDL_PollEvent(&event))
        {

            if(event.type == SDL_QUIT)
            {
                running = false;
            }


            if(event.type == SDL_KEYDOWN)
            {

                if(event.key.keysym.sym == SDLK_RETURN)
                {


                    //ホーム → ゲーム
                if(scene == HOME)
                {
                    scene = GAME;

                    //プレイヤー初期化
                    playerRect.x = 100;
                    playerRect.y = 500;

                    velocityY = 0;
                    jump = false;


                    //樽初期化
                    barrelRect.x = 200;
                    barrelRect.y = 500;

                    barrelSpeed = 2;
                }


                    //クリア → ホーム
                    else if(scene == CLEAR)
                    {
                        scene = HOME;
                    }



                    //ゲームオーバー → ホーム
                    else if(scene == GAMEOVER)
                    {
                        scene = HOME;
                    }


                }

            }

        }

        const Uint8* key =
            SDL_GetKeyboardState(NULL);



        SDL_RenderClear(renderer);



        //=====================
        // HOME
        //=====================
        if(scene == HOME)
        {

            SDL_SetRenderDrawColor(
                renderer,
                30,
                30,
                70,
                255
            );

            SDL_RenderClear(renderer);



            //タイトル

            drawText(
                renderer,
                font,
                "Monkey Fight",
                200,
                150
            );



            //スタート

            drawText(
                renderer,
                font,
                "ENTER START",
                220,
                400
            );



            SDL_RenderPresent(renderer);



            

        }




        //=====================
        // GAME
        //=====================

        else if(scene==GAME)
        {


        SDL_RenderCopy(
        renderer,
        background,
        NULL,
        &bgRect
        );


        //================
        // プレイヤー移動
        //================


        if(key[SDL_SCANCODE_LEFT])
        {
            playerRect.x-=5;
        }


        if(key[SDL_SCANCODE_RIGHT])
        {
            playerRect.x+=5;
        }



        //ジャンプ

        if(
        key[SDL_SCANCODE_SPACE]
        &&
        !jump
        )
        {
            velocityY=-12;
            jump=true;
        }


        //重力

        velocityY+=0.5;

        playerRect.y+=velocityY;



        //================
        // 足場判定
        //================


        for(int i=0;i<floorCount;i++)
        {

            if(
            SDL_HasIntersection(
                &playerRect,
                &floors[i]
            )
            &&
            velocityY>0
            )
            {

                playerRect.y =
                floors[i].y-playerRect.h;


                velocityY=0;

                jump=false;

            }

        }




        //================
        // 樽移動
        //================


        barrelRect.x += barrelSpeed;



        if(
        barrelRect.x<0 ||
        barrelRect.x>750
        )
        {
            barrelSpeed *= -1;
        }




        //樽当たり判定

        if(
        SDL_HasIntersection(
        &playerRect,
        &barrelRect
        )
        )
        {

            scene=GAMEOVER;

        }




        //ゴール

        if(
        SDL_HasIntersection(
        &playerRect,
        &goalRect
        )
        )
        {

            scene=CLEAR;

        }





        //================
        // 描画
        //================



        //足場

        SDL_SetRenderDrawColor(
        renderer,
        150,
        80,
        20,
        255
        );


        for(int i=0;i<floorCount;i++)
        {

            SDL_RenderFillRect(
                renderer,
                &floors[i]
            );

        }



        //プレイヤー

        SDL_RenderCopy(
        renderer,
        player,
        NULL,
        &playerRect
        );



        //ゴール

        SDL_RenderCopy(
        renderer,
        goal,
        NULL,
        &goalRect
        );



        //樽

        SDL_RenderCopy(
        renderer,
        barrel,
        NULL,
        &barrelRect
        );


        }



        //=====================
        // CLEAR
        //=====================


        else if(scene == CLEAR)
        {

            SDL_SetRenderDrawColor(
                renderer,
                0,
                120,
                50,
                255
            );


            SDL_RenderClear(renderer);



            drawText(
                renderer,
                font,
                "GAME CLEAR!",
                200,
                150
            );


            drawText(
                renderer,
                font,
                "ENTER RETURN",
                180,
                400
            );


        }


        //=====================
        // GAME OVER
        //=====================


        else if(scene == GAMEOVER)
        {

            SDL_SetRenderDrawColor(
                renderer,
                150,
                0,
                0,
                255
            );


            SDL_RenderClear(renderer);



            drawText(
                renderer,
                font,
                "GAME OVER",
                220,
                150
            );



            drawText(
                renderer,
                font,
                "ENTER RETURN",
                180,
                400
            );



            SDL_RenderPresent(renderer);

        }


        SDL_RenderPresent(renderer);


        SDL_Delay(16);

    }




    SDL_DestroyTexture(background);
    SDL_DestroyTexture(player);
    SDL_DestroyTexture(goal);


    SDL_DestroyRenderer(renderer);

    SDL_DestroyWindow(window);


    TTF_Quit();
    IMG_Quit();

    SDL_Quit();


    return 0;

}