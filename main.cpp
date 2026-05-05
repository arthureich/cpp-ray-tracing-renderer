#include "rtweekend.h"
#include <fstream>
#include "camera.h"
#include "hittable_list.h"
#include "material.h"
#include "quad.h"
#include "sphere.h"


void my_scene(camera cam) {
    hittable_list world;
    hittable_list lights;

    // Materiais
    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto blue  = make_shared<lambertian>(color(.10, .20, .65)); // 
    auto light = make_shared<diffuse_light>(color(12, 12, 12)); 

    // Sala
    world.add(make_shared<quad>(point3(0,0,0), vec3(0,555,0), vec3(0,0,555), red));       // Parede esquerda 
    world.add(make_shared<quad>(point3(800,0,0), vec3(0,555,0), vec3(0,0,555), green));   // Parede direita 
    world.add(make_shared<quad>(point3(0,0,555), vec3(800,0,0), vec3(0,555,0), blue));    // Parede do fundo 
    world.add(make_shared<quad>(point3(0,0,0), vec3(800,0,0), vec3(0,0,555), white));     // Chão 
    world.add(make_shared<quad>(point3(800,555,555), vec3(-800,0,0), vec3(0,0,-555), white)); // Teto 

    // Luz no teto
    world.add(make_shared<quad>(point3(300,554,227), vec3(200,0,0), vec3(0,0,105), light));
    lights.add(make_shared<quad>(point3(300,554,227), vec3(200,0,0), vec3(0,0,105), shared_ptr<material>()));

    // Objetos
    // Caixa Branca + Esfera Branca 
    shared_ptr<hittable> white_box = box(point3(0,0,0), point3(165,165,165), white);
    white_box = make_shared<rotate_y>(white_box, -18);
    white_box = make_shared<translate>(white_box, vec3(130,0,65));
    world.add(white_box);
    world.add(make_shared<sphere>(point3(212, 215, 147), 50, white)); // Em cima da caixa

    // Caixa de Vidro + Esfera de Vidro 
    auto glass = make_shared<dielectric>(1.5);
    shared_ptr<hittable> glass_box = box(point3(0,0,0), point3(165,165,165), glass);
    glass_box = make_shared<rotate_y>(glass_box, 15);
    glass_box = make_shared<translate>(glass_box, vec3(500,0,295));
    world.add(glass_box);
    world.add(make_shared<sphere>(point3(582, 215, 377), 50, glass));

    // Bloco Retangular Metálico 
    shared_ptr<hittable> metal_block = box(point3(0,0,0), point3(100,330,100), make_shared<metal>(color(0.8, 0.85, 0.88), 0.1));
    metal_block = make_shared<rotate_y>(metal_block, 40);
    metal_block = make_shared<translate>(metal_block, vec3(350, 0, 150));
    world.add(metal_block);

    cam.background        = color(0,0,0);
    cam.defocus_angle     = 0;

    std::streambuf* coutbuf = std::cout.rdbuf();

    // Vista 1: Visão Geral da Sala
    std::ofstream out1("image1final.ppm");
    std::cout.rdbuf(out1.rdbuf());
    std::clog << "Renderizando 1/5...\n";
    cam.vfov     = 50;
    cam.lookfrom = point3(400, 278, -700);
    cam.lookat   = point3(400, 278, 0);
    cam.vup      = vec3(0,1,0);
    cam.render(world, lights);
    out1.flush(); out1.close();

    // Vista 2: Foco na caixa branca
    std::ofstream out2("image2final.ppm");
    std::cout.rdbuf(out2.rdbuf());
    std::clog << "Renderizando 2/5...\n";
    cam.vfov     = 35;
    cam.lookfrom = point3(100, 100, -350);
    cam.lookat   = point3(212, 100, 147);
    cam.render(world, lights);
    out2.flush(); out2.close();

    // Vista 3: Visão de trás da caixa de vidro
    std::ofstream out3("image3final.ppm");
    std::cout.rdbuf(out3.rdbuf());
    std::clog << "Renderizando 3/5...\n";
    cam.vfov     = 45;
    cam.lookfrom = point3(582, 180, 500); 
    cam.lookat   = point3(582, 150, 377); 
    cam.render(world, lights);
    out3.flush(); out3.close();

    // Visão lateral
    std::ofstream out4("image4final.ppm");
    std::cout.rdbuf(out4.rdbuf());
    std::clog << "Renderizando 4/5...\n";
    cam.vfov     = 60;
    cam.lookfrom = point3(600, 250, 50); 
    cam.lookat   = point3(350, 165, 150);
    cam.render(world, lights);
    out4.flush(); out4.close();

    // Vista 5: Visão de cima
    std::ofstream out5("image5final.ppm");
    std::cout.rdbuf(out5.rdbuf());
    std::clog << "Renderizando 5/5...\n";
    cam.vfov     = 55;
    cam.lookfrom = point3(750, 450, -150); // 
    cam.lookat   = point3(400, 0, 278);
    cam.render(world, lights);
    out5.flush(); out5.close();

    std::cout.rdbuf(coutbuf);
    std::clog << "Concluido\n";
}

int main() {
    int quality;
    std::cout << "Escolha a qualidade (0=Rapido, 1=Normal, 2=Final): ";
    std::cin >> quality;
    hittable_list world;

    auto red   = make_shared<lambertian>(color(.65, .05, .05));
    auto white = make_shared<lambertian>(color(.73, .73, .73));
    auto green = make_shared<lambertian>(color(.12, .45, .15));
    auto light = make_shared<diffuse_light>(color(15, 15, 15));

    // Cornell box 
    world.add(make_shared<quad>(point3(555,0,0), vec3(0,0,555), vec3(0,555,0), green));
    world.add(make_shared<quad>(point3(0,0,555), vec3(0,0,-555), vec3(0,555,0), red));
    world.add(make_shared<quad>(point3(0,555,0), vec3(555,0,0), vec3(0,0,555), white));
    world.add(make_shared<quad>(point3(0,0,555), vec3(555,0,0), vec3(0,0,-555), white));
    world.add(make_shared<quad>(point3(555,0,555), vec3(-555,0,0), vec3(0,555,0), white));

    world.add(make_shared<quad>(point3(213,554,227), vec3(130,0,0), vec3(0,0,105), light));

    // Box
    shared_ptr<hittable> box1 = box(point3(0,0,0), point3(165,330,165), white);
    box1 = make_shared<rotate_y>(box1, 15);
    box1 = make_shared<translate>(box1, vec3(265,0,295));
    world.add(box1);

    // Glass 
    auto glass = make_shared<dielectric>(1.5);
    world.add(make_shared<sphere>(point3(190,90,190), 90, glass));

    // Light 
    auto empty_material = shared_ptr<material>();
    hittable_list lights;
    lights.add(
        make_shared<quad>(point3(343,554,332), vec3(-130,0,0), vec3(0,0,-105), empty_material));
    lights.add(make_shared<sphere>(point3(190, 90, 190), 90, empty_material));

    camera cam;
    cam.aspect_ratio      = 1.0;

    switch (quality) {
        case 0: 
            std::clog << ">> Renderizando em MODO RÁPIDO <<\n";
            cam.image_width       = 500;
            cam.samples_per_pixel = 300;
            cam.max_depth         = 30;
            break;

        case 1: 
            std::clog << ">> Renderizando em MODO NORMAL <<\n";
            cam.image_width       = 600;
            cam.samples_per_pixel = 500;
            cam.max_depth         = 30;
            break;

        case 2: 
            std::clog << ">> Renderizando em MODO FINAL <<\n";
            cam.image_width       = 800;
            cam.samples_per_pixel = 12500;
            cam.max_depth         = 50;
            break;
        
        default: 
            std::clog << ">> Renderizando em MODO NORMAL <<\n";
            cam.image_width       = 600;
            cam.samples_per_pixel = 800;
            cam.max_depth         = 30;
            break;
    }
    cam.background        = color(0,0,0);

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0;


    switch (2) {
        case 1:
            cam.render(world, lights);
            break;
        case 2:
            my_scene(cam);
            break;
        default:
            cam.render(world, lights);
            break;
    }
}
