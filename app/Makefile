# Compilateur et options
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I/usr/include/SFML -I./model -I./model/plateau -I./vue
LDFLAGS = -lsfml-system -lsfml-graphics -lsfml-window

# Répertoires
SRC_DIR = ./model ./model/plateau ./vue ./controleur ./util
BUILD_DIR = ./build
BIN_DIR = ./bin

# Cibles
TARGET = $(BIN_DIR)/ebaucheVue

# Récupérer tous les fichiers sources
SOURCES = $(foreach dir, $(SRC_DIR), $(wildcard $(dir)/*.cpp))
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

# Règle principale
all: run

# Génération de l'exécutable final
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $^ -o $@ $(LDFLAGS)

# Exécuter le programme
run: $(TARGET)
	@echo "Lancement de $(TARGET)..."
	./$(TARGET)

# Règle générique pour les fichiers objets
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Créer le répertoire build
$(BUILD_DIR)/%:
	@mkdir -p $@

# Créer le répertoire bin
$(BIN_DIR):
	@mkdir -p $@

# Nettoyage
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean run

