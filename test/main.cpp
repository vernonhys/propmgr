#include <iostream>
#include <memory>
#include <string>
#include "manager.h"

struct Circle {
    std::string n = "Circle";
    void Log() const { std::cout << n << std::endl; }
};
struct Square {
    std::string n = "Square";
    void Log() const { std::cout << n << std::endl; }
};
struct Triangle {
    std::string n = "Triangle";
    void Log() const { std::cout << n << std::endl; }
};
struct Trapezoid {
    Trapezoid() = default;
    Trapezoid(std::string str) { n = str; }
    std::string n = "Trapezoid";
    void Log() const { std::cout << n << std::endl; }
};
int main() {
    Circle c;
    Triangle* t = new Triangle();
    std::shared_ptr<Trapezoid> tra_sptr = std::make_shared<Trapezoid>();
    std::unique_ptr<Trapezoid> tra_uptr = std::make_unique<Trapezoid>();

    ppm::PropertyManager* mgr = new ppm::PropertyManager();
    // add
    auto id_c = mgr->Add("circle", c);
    auto id_s = mgr->Add("square", Square{});
    auto id_t = mgr->Add("triangle", t);
    auto id_tra_sptr = mgr->Add("trapezoid sptr", tra_sptr);
    auto id_tra_uptr = mgr->Add("trapezoid uptr", std::move(tra_uptr));
    // get
    auto circle = mgr->Get<Circle>("circle");
    auto square = mgr->Get<Square>(id_s);
    auto triangle = *mgr->Get<Triangle*>(id_t);
    auto trapezoid_sptr = mgr->Get<std::shared_ptr<Trapezoid>>(id_tra_sptr);
    auto trapezoid_uptr = mgr->Get<std::unique_ptr<Trapezoid>>(id_tra_uptr);
    // set
    mgr->Set(id_t, Triangle{"triangle set by id"});
    triangle->Log();
    mgr->Set("triangle", Triangle{"triangle set by name"});
    triangle->Log();
    mgr->Set(id_tra_sptr,
             std::make_shared<Trapezoid>("trapezoid sptr set by id"));
    trapezoid_sptr->get()->Log();
    mgr->Set(id_tra_uptr,
             std::make_unique<Trapezoid>("trapezoid uptr set by id"));
    auto new_trapezoid_uptr = mgr->Get<std::unique_ptr<Trapezoid>>(id_tra_uptr);
    new_trapezoid_uptr->get()->Log();
    // remove
    std::vector<uint64_t> delete_ids{id_s, id_c, id_t, id_tra_sptr,
                                     id_tra_uptr};
    std::cout << mgr->Remove(delete_ids) << std::endl;
    // destory
    delete t;
    t = nullptr;
    delete mgr;
    mgr = nullptr;
}