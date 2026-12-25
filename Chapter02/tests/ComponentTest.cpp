// Para executar no Linux, salve este arquivo em qualquer pasta e use o terminal:
// cd /home/oliver/Documents/projects/game_programming_cpp
// c++ -std=c++23 -IChapter02/includes -Icmake-build-debug/_deps/sdl3-src/include -Icmake-build-debug/_deps/sdl3-build/include-revision "/caminho/para/ComponentTest.cpp" Chapter02/src/Component.cpp Chapter02/src/Actor.cpp -o /tmp/component-test
// /tmp/component-test
#include "Actor.h"
#include "Component.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

#ifdef NDEBUG
#error "Compile sem NDEBUG para habilitar as verificacoes."
#endif

// Este componente permite observar as chamadas feitas pela interface de Component.
class ComponenteDeTeste : public Component {
public:
    ComponenteDeTeste(Actor* dono, bool& destruido)
        : Component(dono), foiDestruido(destruido) {}

    Actor* Dono() const { return mOwner; }

    void Update(float deltaTime) override {
        tempoAcumulado += deltaTime;
    }

    ~ComponenteDeTeste() override {
        foiDestruido = true;
    }

    float tempoAcumulado = 0.0f;

private:
    bool& foiDestruido;
};

int main() {
    // Preparar. O ator e a variável de observação vivem até o fim do teste.
    Actor ator(Vector2{200, 60}, nullptr);
    bool destruido = false;
    auto componente = std::make_unique<ComponenteDeTeste>(&ator, destruido);

    // Verificar se o construtor da classe base guardou o dono correto.
    assert(componente->Dono() == &ator);
    std::cout << "[OK] O componente aponta para o ator esperado." << std::endl;

    // Agir pela interface da classe base. O unique_ptr continua sendo o dono.
    Component& base = *componente;
    base.Update(0.25f);
    base.Update(0.25f);

    // Verificar. Os valores 0.25 e 0.5 têm representação binária exata.
    assert(componente->tempoAcumulado == 0.5f);
    std::cout << "[OK] Duas atualizacoes de 0,25 s somaram 0,5 s." << std::endl;

    // Transferir a propriedade e testar a destruição pela classe base.
    std::unique_ptr<Component> dono = std::move(componente);
    assert(!destruido);
    dono.reset();
    assert(destruido);
    std::cout << "[OK] O destrutor da classe derivada foi chamado." << std::endl;
}
