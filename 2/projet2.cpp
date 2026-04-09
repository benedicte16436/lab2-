
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <iomanip>


enum class ServiceType {
    Electricity = 1,
    Water,
    Heating,
    Gas
};


std::string serviceTypeToString(ServiceType st) {
    switch (st) {
    case ServiceType::Electricity: return "Électricité";
    case ServiceType::Water:       return "Eau";
    case ServiceType::Heating:     return "Chauffage";
    case ServiceType::Gas:         return "Gaz";
    default:                       return "Inconnu";
    }
}

class TariffManager {
private:
    std::unordered_map<ServiceType, double> tariffs;
    static TariffManager* instance;

    TariffManager() {}
    TariffManager(const TariffManager&) = delete;
    TariffManager& operator=(const TariffManager&) = delete;

public:
    static TariffManager* getInstance() {
        if (!instance) instance = new TariffManager();
        return instance;
    }

    static void destroy() {
        delete instance;
        instance = nullptr;
    }

    void setTariff(ServiceType type, double price) { tariffs[type] = price; }

    double getTariff(ServiceType type) const {
        auto it = tariffs.find(type);
        return (it != tariffs.end()) ? it->second : 0.0;
    }

    bool hasTariff(ServiceType type) const { return tariffs.count(type) > 0; }
};

TariffManager* TariffManager::instance = nullptr;

class ConsumedService {
public:
    ServiceType type;
    double volume;

    ConsumedService(ServiceType t, double v) : type(t), volume(v) {}
};


class Resident {
private:
    std::string lastName;
    std::vector<ConsumedService*> services;

public:
    explicit Resident(std::string name) : lastName(std::move(name)) {}


    ~Resident() {
        for (auto s : services) delete s;
        services.clear();
    }

    const std::string& getLastName() const { return lastName; }

    void addService(ServiceType type, double volume) {
        services.push_back(new ConsumedService(type, volume));
    }

    double calculateTotalBill() const {
        double total = 0;
        TariffManager* tm = TariffManager::getInstance();
        for (auto s : services) {
            total += s->volume * tm->getTariff(s->type);
        }
        return total;
    }
};


class Zhes {
private:
    std::vector<Resident*> residents;

public:
    ~Zhes() {
        for (auto r : residents) delete r;
    }

    void addResident(const std::string& name) {
        residents.push_back(new Resident(name));
    }

    Resident* findResident(const std::string& name) {
        for (auto r : residents) {
            if (r->getLastName() == name) return r;
        }
        return nullptr;
    }

    double calculateAllServicesCost() const {
        double total = 0;
        for (auto r : residents) total += r->calculateTotalBill();
        return total;
    }
};



void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double readDouble(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) return val;
        std::cout << "Erreur : veuillez entrer un nombre positif.\n";
        clearInput();
    }
}

int readInt(const std::string& prompt, int min, int max) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= min && val <= max) return val;
        std::cout << "Erreur : choisissez une option entre " << min << " et " << max << ".\n";
        clearInput();
    }
}


int main() {

    setlocale(LC_ALL, "fr_FR.UTF-8");
    Zhes zhes;
    TariffManager* tm = TariffManager::getInstance();

    while (true) {
        std::cout << "\n--- Menu Régie ---\n"
            << "1. Saisir les tarifs\n"
            << "2. Ajouter un résident\n"
            << "3. Enregistrer une consommation\n"
            << "4. Total par nom du résident\n"
            << "5. Coût total de tous les services\n"
            << "0. Quitter\n";

        int choice = readInt("Votre choix : ", 0, 5);

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            std::cout << "1. Électricité 2. Eau 3. Chauffage 4. Gaz\n";
            int type = readInt("Type de service : ", 1, 4);
            double price = readDouble("Prix par unité : ");
            tm->setTariff(static_cast<ServiceType>(type), price);
            break;
        }
        case 2: {
            std::cout << "Entrez le nom du résident : ";
            std::string name; std::cin >> name;
            zhes.addResident(name);
            break;
        }
        case 3: {
            std::cout << "Nom du résident : ";
            std::string name; std::cin >> name;
            Resident* r = zhes.findResident(name);
            if (r) {
                std::cout << "1. Électricité 2. Eau 3. Chauffage 4. Gaz\n";
                int type = readInt("Type de service : ", 1, 4);
                if (!tm->hasTariff(static_cast<ServiceType>(type))) {
                    std::cout << "Veuillez d'abord définir le tarif !\n";
                }
                else {
                    double vol = readDouble("Volume consommé : ");
                    r->addService(static_cast<ServiceType>(type), vol);
                }
            }
            else std::cout << "Résident non trouvé.\n";
            break;
        }
        case 4: {
            std::cout << "Nom du résident : ";
            std::string name; std::cin >> name;
            Resident* r = zhes.findResident(name);
            if (r) std::cout << "Montant à payer : " << std::fixed << std::setprecision(2) << r->calculateTotalBill() << " €\n";
            else std::cout << "Résident non trouvé.\n";
            break;
        }
        case 5:
            std::cout << "Coût total des services de la régie : " << zhes.calculateAllServicesCost() << " €\n";
            break;
        }
    }

    TariffManager::destroy();
    return 0;
}

