#pragma once
#include "gl_includes.h"
#include "model.h"
#include <cmath>
#include <string>
#include <vector>

// Stato della gara
enum RaceState {
  COUNTDOWN, // Conto alla rovescia prima della partenza
  RACING,    // Gara in corso
  FINISHED   // Un cubo ha vinto
};

// Struttura per un'auto che corre sulla pista ovale
struct RacingCar {
  float angle;      // Angolo corrente sulla pista (radianti)
  float speed;      // Velocità angolare (radianti/secondo)
  float r, g, b;    // Colore RGB
  std::string name; // Nome dell'auto
  int lane;         // Corsia (0, 1, 2)
  int laps;         // Giri completati
  float laneOffset; // Offset dalla corsia centrale
  float modelScale; // Scala del modello
  Model *carModel;  // Puntatore al modello 3D

  void init(int laneNum, float red, float green, float blue,
            const std::string &carName, Model *model, float scale);
  void update(double deltaTime);
  void draw(float trackRadiusX, float trackRadiusZ);
  void getPosition(float trackRadiusX, float trackRadiusZ, float &outX,
                   float &outZ);
};

// Struttura per un coriandolo
struct Confetti {
  float x, y, z;    // Posizione
  float vx, vy, vz; // Velocità
  float r, g, b;    // Colore
  float size;       // Dimensione
  float rotation;   // Rotazione
  float rotSpeed;   // Velocità di rotazione
  bool active;      // Se è ancora visibile
};

// Struttura principale della scena
struct Scene {
  std::vector<RacingCar> cars;
  RaceState currentState;
  double totalTime;
  double countdownTime;
  int winnerIndex;

  // Modelli 3D
  Model racingCarModel;
  Model camaroModel;
  Model musclecarModel;

  // Parametri pista ovale
  float trackRadiusX; // Raggio X dell'ovale (più largo)
  float trackRadiusZ; // Raggio Z dell'ovale
  float laneWidth;
  int totalLaps; // Giri da completare per vincere

  // Coriandoli per la vittoria
  std::vector<Confetti> confetti;
  bool confettiSpawned;

  // Sfondo
  GLuint backgroundTexture;
  bool backgroundLoaded;

  void init();
  void update(double deltaTime, GLFWwindow *window);
  void render();

  void drawOvalTrack();
  void drawStartFinishLine();
  void drawBackground();
  bool loadBackgroundTexture(const std::string &path);
};
