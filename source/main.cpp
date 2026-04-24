#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"
#include <box2d.h>
#include <vector>

struct PhysicsBox
{
    b2Body* body;
    float width;
    float height;
    float angle = 0; //Declaro el ángulo acá para poder informarlo en el dibujado
    Color color;

public:
    /*Creo una función para spawnear las cajas al presionar la barra espaciadora.
    Paso por parámetro el mundo donde se crean, el vector donde van a almacenarse*/
    void create_box(b2World& _world, std::vector<PhysicsBox>& _boxes) {
        //Cambio de ángulo
        if (IsKeyDown(KEY_LEFT)) angle -= 0.5;
        if (IsKeyDown(KEY_RIGHT)) angle += 0.5;

        if (IsKeyPressed(KEY_SPACE)) {

            for (int i = 0; i < 4; i++) { //Mantengo el código proporcionado por la cátedra en el modelo, sin modificar demasiado la estructura

                b2BodyDef boxDef;
                boxDef.type = b2_dynamicBody;
                boxDef.position.Set(300.0f + i * 80.0f, 80.0f + i * 20.0f);
                boxDef.angle = angle * DEG2RAD;

                b2Body* boxBody = _world.CreateBody(&boxDef);

                b2PolygonShape boxShape;
                boxShape.SetAsBox(25.0f, 25.0f);

                b2FixtureDef boxFixture;
                boxFixture.shape = &boxShape;
                boxFixture.density = 4.0f;
                boxFixture.friction = 0.2f;
                boxFixture.restitution = 0.2f;

                boxBody->CreateFixture(&boxFixture);

                _boxes.push_back({ boxBody, 50.0f, 50.0f, angle, {51, 14, 31, 255} });
            }
        }
    }

    void draw_angle_text(float _pos_x, float _pos_y, int _font_size) {
        DrawText(TextFormat("Angulo actual: %.2f", angle), _pos_x, _pos_y, _font_size, WHITE);
    }

};

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Mavix despierta");
    SetTargetFPS(60);

    Color fondo = { 143, 171, 126, 255 };
    Color sueloColor = Fade(BLACK, 0.7f);

    // Mundo físico
    b2Vec2 gravity(0.0f, 9.8f);
    b2World world(gravity);

    // -----------------------------
    // Suelo estático
    // -----------------------------
    b2BodyDef groundDef;
    groundDef.type = b2_staticBody;
    groundDef.position.Set(screenWidth / 2.0f, screenHeight - 40.0f);
    b2Body* groundBody = world.CreateBody(&groundDef);

    b2PolygonShape groundShape;
    groundShape.SetAsBox(screenWidth / 2.0f, 20.0f);
    groundBody->CreateFixture(&groundShape, 0.0f);

    PhysicsBox spawner;
    std::vector<PhysicsBox> boxes;


    while (!WindowShouldClose())
    {

        //Llamo a crear cajas
        spawner.create_box(world, boxes);

        // Avanzar simulación
        world.Step(1.0f / 60.0f, 8, 3);

        BeginDrawing();
        ClearBackground(fondo);

        //Suelo visual
        DrawRectangle(0, screenHeight - 85, screenWidth, 90, sueloColor);

        // Dibujar cajas
        for (const auto& box : boxes)
        {
            b2Vec2 pos = box.body->GetPosition();
            float angle = box.body->GetAngle() * RAD2DEG;

            Rectangle rect = {
                pos.x - box.width / 2.0f,
                pos.y - box.height / 2.0f,
                box.width,
                box.height
            };

            Vector2 origin = { box.width / 2.0f, box.height / 2.0f };
            DrawRectanglePro(rect, origin, angle, box.color);
        }

        // Panel superior
        DrawRectangle(90, 50, 820, 90, Fade(BLACK, 0.18f));
        DrawText("Generador de cajas", 350, 55, 28, WHITE);
        DrawText("Presione las flechas para cambiar el angulo. Presione la barra espaciadora para crear la caja.",
            95, 90, 18, WHITE);
        spawner.draw_angle_text(410, 115, 18);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}