#include <SFML/Window/Event.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <utility>
#include <vector>
#include <cmath>

constexpr int TILE=5;

struct Bottom{
    std::pair<int,int> pos;
    int weight=TILE*20;
    int height=TILE*10;
};

struct Proj{
    sf::Vector2f pos;
    float scale;
};

struct World{
    int cell=180;

    float angleX=0.3f;
    float angleY=0.4f;
    float angleZ=0.0f;

    std::vector<std::vector<int>> world={
        200,std::vector<int>(500,0)
    };

    int middle=cell/2;
    int row=world.size();
    int col=world[0].size();

    std::vector<Bottom> bottoms;
    int currentRotationMode=0;

    enum ROTATION{
        rotateInX, rotateInY, rotateInZ, Default
    };

    ROTATION rotting=Default;

    void BottomRotateX(sf::RenderWindow& window, sf::Font& font){
        auto& bot=bottoms[0];
        sf::RectangleShape op(sf::Vector2f(TILE*20, TILE*10)); //COLUMNA, FILA
        op.setFillColor(sf::Color::Green);
        op.setPosition(sf::Vector2f(bot.pos.first, bot.pos.second));
        window.draw(op);

        //bot.pos={TILE*2, TILE*2};
        //bottoms.push_back(bot);

        sf::Text text(font, "", 15);
        text.setFillColor(sf::Color::Black);
        text.setString("Rotate in\n X");
        text.setPosition(sf::Vector2f(bot.pos.first+TILE, bot.pos.second+TILE));
        window.draw(text);
    }

    void BottomRotateY(sf::RenderWindow& window, sf::Font& font){
        auto& bot=bottoms[1];
        sf::RectangleShape op(sf::Vector2f(TILE*20, TILE*10));
        op.setFillColor(sf::Color::Cyan);
        op.setPosition(sf::Vector2f(bot.pos.first, bot.pos.second));
        window.draw(op);

        //bot.pos={TILE*2, TILE*14};
        //bottoms.push_back(bot);

        sf::Text text(font, "", 15);
        text.setFillColor(sf::Color::Black);
        text.setString("Rotate in\n Y");
        text.setPosition(sf::Vector2f(bot.pos.first+TILE, bot.pos.second+TILE));
        window.draw(text);
    }

    void BottomRotateZ(sf::RenderWindow& window, sf::Font& font){
        auto& bot=bottoms[2];
        sf::RectangleShape op(sf::Vector2f(TILE*20, TILE*10));
        op.setFillColor(sf::Color::Magenta);
        op.setPosition(sf::Vector2f(bot.pos.first, bot.pos.second));
        window.draw(op);

        //bot.pos={TILE*2, TILE*26};
        //bottoms.push_back(bot);

        sf::Text text(font, "", 15);
        text.setFillColor(sf::Color::Black);
        text.setString("Rotate in\n Z");
        text.setPosition(sf::Vector2f(bot.pos.first+TILE, bot.pos.second+TILE));
        window.draw(text);
    }

    void initBottoms(){
        bottoms.clear();

        Bottom bx;
        bx.pos = {TILE*2, TILE*2};
        bottoms.push_back(bx);

        Bottom by;
        by.pos = {TILE*2, TILE*14};
        bottoms.push_back(by);

        Bottom bz;
        bz.pos = {TILE*2, TILE*26};
        bottoms.push_back(bz);
    }

    void drawBottoms(sf::RenderWindow& window, sf::Font& font){
        BottomRotateX(window, font);
        BottomRotateY(window, font);
        BottomRotateZ(window, font);
    }

    Proj project(float x, float y, float z){
        float scale=5.0f;

        float sx=x*scale;
        float sy=y*scale;

        sx+=middle*TILE;
        sy=(middle*TILE)-sy;

        return {{sx,sy}, 1.0f};
    }

    std::vector<float> rotated(float x, float y, float z){
        //Y
        //float xr=x*std::cos(angleY)+z*std::sin(angleY);
        //float zr=-x*std::sin(angleY)+z*std::cos(angleY);
        //float yr=y;

        //X
        float yr=y*std::cos(angleX)-z*std::sin(angleX);
        float zr=y*std::sin(angleX)+z*std::cos(angleX);
        float xr=x;

        //Y
        float xr2=xr*std::cos(angleY)+zr*std::sin(angleY);
        float zr2=-xr*std::sin(angleY)+zr*std::cos(angleY);
        float yr2=yr;
        
        //Z
        float xr3=xr2*std::cos(angleZ)-yr2*std::sin(angleZ);
        float yr3=xr2*std::sin(angleZ)+yr2*std::cos(angleZ);
        float zr3=zr2;

        return {xr3, yr3, zr3};
    }

    bool verify(Bottom& bot, int& row, int& col){
        return{
            col>=bot.pos.first && col<=bot.pos.first+bot.weight &&
            row>=bot.pos.second && row<=bot.pos.second+bot.height
        };
    }
};

/*struct Transforms{
    int AxisSelection=0;

    sf::Vector3f rotateAxeX(float x, float y, float z, World& w){
        if(AxisSelection==1) w.angleX+=0.01f;
        float xr=x;
        float yr=y*std::cos(w.angleX)-z*std::sin(w.angleX);
        float zr=y*std::sin(w.angleX)+z*std::cos(w.angleX);

        return {xr,yr,zr};
    }

    sf::Vector3f rotateAxeY(float x, float y, float z, World& w){
        if(AxisSelection==2) w.angleY+=0.01f;
        float xr=x*std::cos(w.angleY)-z*std::sin(w.angleY);
        float yr=y;
        float zr=z*std::cos(w.angleY)-x*std::sin(w.angleY);

        return {xr,yr,zr};
    }

    sf::Vector3f rotateAxeZ(float x, float y, float z, World& w){
        if(AxisSelection==3) w.angleZ+=0.01f;
        float xr=x*std::cos(w.angleZ)-y*std::sin(w.angleZ);
        float yr=x*std::sin(w.angleZ)+y*std::cos(w.angleZ);
        float zr=z;

        return {xr,yr,zr};
    }
};*/

struct Box{
    sf::Vector2f drawNode(float x, float y, float z, sf::RenderWindow& window, World& w){
        sf::CircleShape Node(float(TILE-3));

        auto Rot=w.rotated(x,y,z);
        auto Proj=w.project(Rot[0], Rot[1], Rot[2]);

        Node.setFillColor(sf::Color::White);
        Node.setPosition(Proj.pos);

        window.draw(Node);
        return Proj.pos;
    }

    void drawEdge(sf::Vector2f& PointX, sf::Vector2f& PointY, sf::RenderWindow& window, 
                  World& w){
        sf::VertexArray line(sf::PrimitiveType::Lines);
        sf::Vertex Start;
        sf::Vertex End;

        Start.position=PointX;
        Start.color=sf::Color::Red;

        End.position=PointY;
        End.color=sf::Color::Green;

        line.append(Start);
        line.append(End);

        window.draw(line);
    }

    void executeBox(sf::RenderWindow& window, World& w){
        float x1=10.0f, y1=10.0f, z1=10.0f;
        float x2=10.0f, y2=10.0f, z2=-10.0f;
        float x3=-10.0f, y3=10.0f, z3=-10.0f;
        float x4=-10.0f, y4=10.0f, z4=10.0f;
        sf::Vector2f Point1=drawNode(x1,y1,z1,window,w); //funciones escalables
        sf::Vector2f Point2=drawNode(x2,y2,z2,window,w);
        sf::Vector2f Point3=drawNode(x3,y3,z3,window,w);
        sf::Vector2f Point4=drawNode(x4,y4,z4,window,w);

        //BASE INFERIOR
        float x11=10.0f, y11=0.0f, z11=10.0f;
        float x22=10.0f, y22=0.0f, z22=-10.0f;
        float x33=-10.0f, y33=0.0f, z33=-10.0f;
        float x44=-10.0f, y44=0.0f, z44=10.0f;

        sf::Vector2f Point11=drawNode(x11,y11,z11,window,w);
        sf::Vector2f Point22=drawNode(x22,y22,z22,window,w);
        sf::Vector2f Point33=drawNode(x33,y33,z33,window,w);
        sf::Vector2f Point44=drawNode(x44,y44,z44,window,w);
        
        //LUEGO UNIR NODOS CON ARISTAS
        drawEdge(Point1, Point2, window, w); //De nodo a nodo
        drawEdge(Point2, Point3, window, w);
        drawEdge(Point3, Point4, window, w);
        drawEdge(Point4, Point1, window, w);

        drawEdge(Point11, Point22, window, w);
        drawEdge(Point22, Point33, window, w);
        drawEdge(Point33, Point44, window, w);
        drawEdge(Point44, Point11, window, w);

        drawEdge(Point11, Point1, window, w); //De nodo a nodo
        drawEdge(Point22, Point2, window, w);
        drawEdge(Point33, Point3, window, w);
        drawEdge(Point44, Point4, window, w);

        if(w.rotting==w.ROTATION::rotateInX){
            //t.rotateAxeX(x1,y1,z1,w);
            w.angleX+=0.01f;
            //t.AxisSelection=1;
            //t.rotateAxeX(x1,y1,z1,w);
        }else if(w.rotting==w.ROTATION::rotateInY){
            w.angleY+=0.01f;
            //t.AxisSelection=2;
            //t.rotateAxeY(x1,y1,z1,w);
        }else if(w.rotting==w.ROTATION::rotateInZ){
            w.angleZ+=0.01f;
            //t.AxisSelection=3;
            //t.rotateAxeZ(x1,y1,z1,w);
        }
    }
};

void execute(){
    World w;
    Box b;
    //Transforms t;

    w.initBottoms();

    bool dragging=false;
    sf::Vector2i lastMouse;

    sf::RenderWindow window{
        sf::VideoMode(
                {
                static_cast<unsigned>(TILE*w.col),
                static_cast<unsigned>(TILE*w.row)
                }
        ), "FIGURAS 3D"
    };

    window.setFramerateLimit(50);

    sf::Font font;
    if(!font.openFromFile("arial.ttf")) std::cerr<<"No se pudo cargar el archivo\n";

    while(window.isOpen()){
        while(const std::optional event=window.pollEvent()){
            if(event->is<sf::Event::Closed>()) window.close();
            if(event->is<sf::Event::MouseButtonPressed>()){
                if(event->getIf<sf::Event::MouseButtonPressed>()->button==sf::Mouse::Button::Left){
                    dragging=true;
                    lastMouse=sf::Mouse::getPosition(window);
                }
            }
            if(event->is<sf::Event::MouseButtonReleased>()){
                if(event->getIf<sf::Event::MouseButtonReleased>()->button==sf::Mouse::Button::Left){
                    dragging=false;
                }
            }
            
            //CONDICIONAL PARA BOTONES
            if(const auto* mouseButtonPressed=event->getIf<sf::Event::MouseButtonPressed>()){
                int col=mouseButtonPressed->position.x;
                int row=mouseButtonPressed->position.y;

                if(w.verify(w.bottoms[0], row, col)){
                    w.rotting=w.ROTATION::rotateInX;
                }
                if(w.verify(w.bottoms[1], row, col)){
                    w.rotting=w.ROTATION::rotateInY;
                }
                if(w.verify(w.bottoms[2], row, col)){
                    w.rotting=w.ROTATION::rotateInZ;
                }
            }

            //CONDICIONAL PARA ROTACION CON MOUSE
            if(dragging){
                sf::Vector2i current=sf::Mouse::getPosition(window);
                sf::Vector2i delta=current-lastMouse;

                w.angleY+=delta.x*0.005f;
                w.angleX+=delta.y*0.005f;

                lastMouse=current;
            }
        }

        window.clear();
        w.drawBottoms(window, font);
        b.executeBox(window, w);
        window.display();
    }
}

int main(){
    execute();
    return 0;
}
