#include <iostream>
#include <string>
#include <vector>

class Pokemon {
protected:
    std::string name;
    int level;

public:
    Pokemon(const std::string& name, int level) : name(name), level(level) {}
    virtual ~Pokemon() {
        std::cout << "Your " << name << " has fainted" << std::endl;
    }

    virtual void attack() const = 0;
    virtual void defend() const = 0; 
    virtual void evolve() = 0;       

    void display() const {
        std::cout << "Name: " << name << ", Level: " << level << std::endl;
    }
};

class PokemonType : public Pokemon {
protected:
    std::string typeName;
public:
    PokemonType(const std::string& name, int level, std::string type) 
        : Pokemon(name, level), typeName(type) {}

    void declareType() const {
        std::cout << "Type: " << typeName << std::endl;
    }
};

class ElectricPokemon : public PokemonType {
public:
    ElectricPokemon(const std::string& name, int level) : PokemonType(name, level, "Electric") {}
    void defend() const override { std::cout << name << " uses Light Screen" << std::endl; }
};

class FirePokemon : public PokemonType {
public:
    FirePokemon(const std::string& name, int level) : PokemonType(name, level, "Fire") {}
    void defend() const override { std::cout << name << " uses Fire Spin to block" << std::endl; }
};

class GrassPokemon : public PokemonType {
public:
    GrassPokemon(const std::string& name, int level) : PokemonType(name, level, "Grass") {}
    void defend() const override { std::cout << name << " uses Razor Leaf shield" << std::endl; }
};

class Pikachu : public ElectricPokemon {
public:
    Pikachu(int level) : ElectricPokemon("Pikachu", level) {}
    void attack() const override { std::cout << name << " uses Thunderbolt" << std::endl; }
    void evolve() override { name = "Raichu"; level++; }
};

class Charmander : public FirePokemon {
public:
    Charmander(int level) : FirePokemon("Charmander", level) {}
    void attack() const override { std::cout << name << " uses Flamethrower" << std::endl; }
    void evolve() override { name = "Charmeleon"; level++; }
};

class Bulbasaur : public GrassPokemon {
public:
    Bulbasaur(int level) : GrassPokemon("Bulbasaur", level) {}
    void attack() const override { std::cout << name << " uses Vine Whip" << std::endl; }
    void evolve() override { name = "Ivysaur"; level++; }
};

class Dito : public Pokemon {
private:
    Pokemon* otherPokemon;
public:
    Dito(int level, Pokemon* pokemon) : Pokemon("Dito", level), otherPokemon(pokemon) {}
    void attack() const override { otherPokemon->attack(); }
    void defend() const override { std::cout << "Dito transforms to defend" << std::endl; }
    void evolve() override { std::cout << "Dito cannot evolve permanently" << std::endl; }
};

int main() {
    Pikachu pikachu(10);
    Charmander charmander(12);
    Bulbasaur bulbasaur(8);
    Dito dito(9000, &bulbasaur);

    Pokemon* pokemons[] = { &pikachu, &charmander, &bulbasaur, &dito };

    std::cout << "--- Battle Start ---" << std::endl;

    for (Pokemon* h : pokemons) {
        h->display();  
        h->attack();   
        h->defend();  
        std::cout << std::endl;
    }

    return 0;
}