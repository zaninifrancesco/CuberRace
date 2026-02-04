#include "scene.h"
#include "stb_image.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================
// RacingCar Implementation
// ============================================

void RacingCar::init(int laneNum, float red, float green, float blue,
                     const std::string &carName, Model *model, float scale) {
  lane = laneNum;
  angle = 0.0f; // Tutti partono dalla linea di partenza

  // Velocità casuale (radianti/secondo)
  speed = 0.4f + (static_cast<float>(rand()) / RAND_MAX) * 0.25f;

  // Offset corsia: -2.5, 0, +2.5 (corsie laterali)
  laneOffset = (lane - 1) * 2.5f;

  r = red;
  g = green;
  b = blue;
  name = carName;
  laps = 0;
  carModel = model;
  modelScale = scale;
}

void RacingCar::update(double deltaTime) {
  float prevAngle = angle;
  angle += speed * deltaTime;

  // Controlla se ha completato un giro
  if (angle >= 2.0f * M_PI) {
    angle -= 2.0f * M_PI;
    laps++;
    std::cout << name << " ha completato il giro " << laps << "!" << std::endl;
  }
}

void RacingCar::getPosition(float trackRadiusX, float trackRadiusZ, float &outX,
                            float &outZ) {
  // Posizione sul percorso ellittico
  float baseX = cos(angle) * trackRadiusX;
  float baseZ = sin(angle) * trackRadiusZ;

  // Offset dalla corsia (perpendicolare alla direzione di movimento)
  float normalX = -sin(angle);
  float normalZ = cos(angle);

  outX = baseX + normalX * laneOffset;
  outZ = baseZ + normalZ * laneOffset;
}

// Helper per disegnare numeri (segmenti) - numeri grandi e ben visibili
void drawNumber(int n) {
  glLineWidth(5.0f);
  glBegin(GL_LINES);

  // Dimensione numero grande
  float w = 0.8f;
  float h = 1.2f;

  if (n == 1) {
    glVertex3f(0, 0, -h / 2);
    glVertex3f(0, 0, h / 2); // Verticale
  } else if (n == 2) {
    glVertex3f(-w / 2, 0, -h / 2);
    glVertex3f(w / 2, 0, -h / 2); // Top
    glVertex3f(w / 2, 0, -h / 2);
    glVertex3f(w / 2, 0, 0); // Right Top
    glVertex3f(-w / 2, 0, 0);
    glVertex3f(w / 2, 0, 0); // Middle
    glVertex3f(-w / 2, 0, 0);
    glVertex3f(-w / 2, 0, h / 2); // Left Bot
    glVertex3f(-w / 2, 0, h / 2);
    glVertex3f(w / 2, 0, h / 2); // Bottom
  } else if (n == 3) {
    glVertex3f(-w / 2, 0, -h / 2);
    glVertex3f(w / 2, 0, -h / 2); // Top
    glVertex3f(w / 2, 0, -h / 2);
    glVertex3f(w / 2, 0, 0); // Right Top
    glVertex3f(-w / 2, 0, 0);
    glVertex3f(w / 2, 0, 0); // Middle
    glVertex3f(w / 2, 0, 0);
    glVertex3f(w / 2, 0, h / 2); // Right Bot
    glVertex3f(-w / 2, 0, h / 2);
    glVertex3f(w / 2, 0, h / 2); // Bottom
  }
  glEnd();
  glLineWidth(1.0f);
}

void RacingCar::draw(float trackRadiusX, float trackRadiusZ) {
  float x, z;
  getPosition(trackRadiusX, trackRadiusZ, x, z);
  float y = 0.0f; // Le auto stanno sul terreno

  // Calcola rotazione dell'auto (tangente alla pista)
  float rotationY = -angle * (180.0f / M_PI);

  // === OMBRA ===
  // Disegna un ovale scuro sotto l'auto
  glPushMatrix();
  glTranslatef(x, 0.02f, z); // Leggermente sopra il terreno
  glRotatef(rotationY + 180.0f, 0.0f, 1.0f, 0.0f); // Stessa rotazione dell'auto

  glDisable(GL_LIGHTING);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glColor4f(0.0f, 0.0f, 0.0f, 0.4f); // Nero semi-trasparente

  // Disegna ellisse per l'ombra (più lunga nella direzione di movimento)
  float shadowScaleX = 0.8f; // Larghezza
  float shadowScaleZ = 1.5f; // Lunghezza (direzione movimento)
  glBegin(GL_TRIANGLE_FAN);
  glNormal3f(0, 1, 0);
  glVertex3f(0, 0, 0);
  for (int i = 0; i <= 16; ++i) {
    float a = (float)i / 16.0f * 2.0f * M_PI;
    glVertex3f(cos(a) * shadowScaleX, 0, sin(a) * shadowScaleZ);
  }
  glEnd();

  glDisable(GL_BLEND);
  glPopMatrix();

  // === AUTO ===
  glPushMatrix();
  glTranslatef(x, y, z);
  glRotatef(rotationY, 0.0f, 1.0f, 0.0f);
  glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
  glScalef(modelScale, modelScale, modelScale);

  // Colore dell'auto
  glColor3f(r, g, b);

  if (carModel && !carModel->vertices.empty()) {
    carModel->draw();
  } else {
    // Fallback: disegna un cubo se il modello non è caricato
    float size = 0.7f;
    float half = size / 2.0f;

    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(-half, 0, half);
    glVertex3f(half, 0, half);
    glVertex3f(half, size, half);
    glVertex3f(-half, size, half);
    glNormal3f(0, 0, -1);
    glVertex3f(-half, 0, -half);
    glVertex3f(-half, size, -half);
    glVertex3f(half, size, -half);
    glVertex3f(half, 0, -half);
    glNormal3f(0, 1, 0);
    glVertex3f(-half, size, -half);
    glVertex3f(-half, size, half);
    glVertex3f(half, size, half);
    glVertex3f(half, size, -half);
    glNormal3f(0, -1, 0);
    glVertex3f(-half, 0, -half);
    glVertex3f(half, 0, -half);
    glVertex3f(half, 0, half);
    glVertex3f(-half, 0, half);
    glNormal3f(1, 0, 0);
    glVertex3f(half, 0, -half);
    glVertex3f(half, size, -half);
    glVertex3f(half, size, half);
    glVertex3f(half, 0, half);
    glNormal3f(-1, 0, 0);
    glVertex3f(-half, 0, -half);
    glVertex3f(-half, 0, half);
    glVertex3f(-half, size, half);
    glVertex3f(-half, size, -half);
    glEnd();
  }

  // === NUMERO SOPRA L'AUTO ===
  // Prima chiudiamo il sistema dell'auto
  glEnable(GL_LIGHTING);
  glPopMatrix();

  // Ora disegniamo il numero in COORDINATE MONDO (senza rotazione dell'auto)
  glDisable(GL_LIGHTING);
  glColor3f(1.0f, 1.0f, 1.0f); // Bianco puro per massimo contrasto

  glPushMatrix();
  glTranslatef(x, 2.0f, z); // Posizione sopra l'auto in coordinate mondo
  // Nessuna rotazione - il numero rimane fisso rispetto al mondo

  drawNumber(lane + 1); // Disegna 1, 2 o 3

  glPopMatrix();
  glEnable(GL_LIGHTING);
}

// ============================================
// Scene Implementation
// ============================================

void Scene::init() {
  srand(static_cast<unsigned int>(time(NULL)));

  // Parametri pista ovale
  trackRadiusX = 15.0f;
  trackRadiusZ = 10.0f;
  laneWidth = 2.0f;
  totalLaps = 3; // 3 giri per vincere

  // Inizializza coriandoli
  confettiSpawned = false;
  confetti.clear();

  // Carica sfondo
  backgroundLoaded = loadBackgroundTexture("stadium_background.png");

  // Carica i modelli 3D
  std::cout << "Caricamento modelli 3D..." << std::endl << std::flush;

  bool model1Loaded = racingCarModel.load(
      "ImageToStl.com_low-poly-racing-car/low-poly-racing-car.obj");
  bool model2Loaded =
      camaroModel.load("ImageToStl.com_chevrolet-camaro/chevrolet-camaro.obj");
  bool model3Loaded = musclecarModel.load(
      "ImageToStl.com_low-poly-musclecar/low-poly-musclecar.obj");

  std::cout << "Modello 1 (racing): " << (model1Loaded ? "OK" : "FALLITO")
            << " (" << racingCarModel.vertices.size() / 3 << " vertici)"
            << std::endl;
  std::cout << "Modello 2 (camaro): " << (model2Loaded ? "OK" : "FALLITO")
            << " (" << camaroModel.vertices.size() / 3 << " vertici)"
            << std::endl;
  std::cout << "Modello 3 (muscle): " << (model3Loaded ? "OK" : "FALLITO")
            << " (" << musclecarModel.vertices.size() / 3 << " vertici)"
            << std::endl;
  std::cout << std::flush;

  // Inizializza 3 auto - stesso modello, colori diversi
  cars.clear();

  RacingCar car1, car2, car3;
  // Tutte usano lo stesso modello (racingCarModel) con colori diversi - scala
  // ridotta
  car1.init(0, 1.0f, 0.2f, 0.2f, "ROSSO", &racingCarModel, 0.008f);
  car2.init(1, 0.2f, 0.8f, 0.2f, "VERDE", &racingCarModel, 0.008f);
  car3.init(2, 0.2f, 0.4f, 1.0f, "BLU", &racingCarModel, 0.008f);

  cars.push_back(car1);
  cars.push_back(car2);
  cars.push_back(car3);

  currentState = COUNTDOWN;
  totalTime = 0.0;
  countdownTime = 3.0;
  winnerIndex = -1;

  std::cout << std::endl;
  std::cout << "=== CUBE RACE - PISTA OVALE ===" << std::endl;
  std::cout << "Gara di " << totalLaps << " giri!" << std::endl;
  std::cout << "La gara sta per iniziare..." << std::endl;
}

void Scene::update(double deltaTime, GLFWwindow *window) {
  totalTime += deltaTime;

  switch (currentState) {
  case COUNTDOWN:
    countdownTime -= deltaTime;
    if (countdownTime <= 0) {
      currentState = RACING;
      std::cout << "VIA!" << std::endl;
    }
    break;

  case RACING:
    // Aggiorna posizione delle auto
    for (auto &car : cars) {
      car.update(deltaTime);
    }

    // Controlla se qualcuno ha completato tutti i giri
    for (size_t i = 0; i < cars.size(); ++i) {
      if (cars[i].laps >= totalLaps && winnerIndex < 0) {
        winnerIndex = static_cast<int>(i);
        currentState = FINISHED;
        std::cout << std::endl;
        std::cout << "==============================" << std::endl;
        std::cout << "=== VINCITORE: " << cars[i].name << " ===" << std::endl;
        std::cout << "==============================" << std::endl;
      }
    }
    break;

  case FINISHED:
    // Continua animazione per un po'
    for (auto &car : cars) {
      car.update(deltaTime * 0.3);
    }

    // Genera coriandoli una volta sola
    if (!confettiSpawned && winnerIndex >= 0) {
      confettiSpawned = true;
      float wx, wz;
      cars[winnerIndex].getPosition(trackRadiusX, trackRadiusZ, wx, wz);

      // Genera 150 coriandoli
      for (int i = 0; i < 150; ++i) {
        Confetti c;
        c.x = wx + ((rand() % 100) / 100.0f - 0.5f) * 2.0f;
        c.y = 1.0f + ((rand() % 100) / 100.0f) * 0.5f;
        c.z = wz + ((rand() % 100) / 100.0f - 0.5f) * 2.0f;
        // Velocità esplosiva verso l'alto e in tutte le direzioni
        c.vx = ((rand() % 100) / 100.0f - 0.5f) * 15.0f;
        c.vy = 8.0f + ((rand() % 100) / 100.0f) * 10.0f;
        c.vz = ((rand() % 100) / 100.0f - 0.5f) * 15.0f;
        // Colori vivaci casuali
        int colorType = rand() % 5;
        if (colorType == 0) {
          c.r = 1.0f;
          c.g = 0.0f;
          c.b = 0.0f;
        } // Rosso
        else if (colorType == 1) {
          c.r = 0.0f;
          c.g = 1.0f;
          c.b = 0.0f;
        } // Verde
        else if (colorType == 2) {
          c.r = 0.0f;
          c.g = 0.0f;
          c.b = 1.0f;
        } // Blu
        else if (colorType == 3) {
          c.r = 1.0f;
          c.g = 1.0f;
          c.b = 0.0f;
        } // Giallo
        else {
          c.r = 1.0f;
          c.g = 0.0f;
          c.b = 1.0f;
        } // Magenta
        c.size = 0.1f + ((rand() % 100) / 100.0f) * 0.15f;
        c.rotation = (rand() % 360) * 1.0f;
        c.rotSpeed = ((rand() % 100) / 100.0f - 0.5f) * 500.0f;
        c.active = true;
        confetti.push_back(c);
      }
    }

    // Aggiorna coriandoli (gravità e movimento)
    for (auto &c : confetti) {
      if (c.active) {
        c.x += c.vx * deltaTime;
        c.y += c.vy * deltaTime;
        c.z += c.vz * deltaTime;
        c.vy -= 15.0f * deltaTime; // Gravità
        c.vx *= 0.99f;             // Attrito aria
        c.vz *= 0.99f;
        c.rotation += c.rotSpeed * deltaTime;
        if (c.y < -1.0f)
          c.active = false; // Rimuovi se troppo in basso
      }
    }

    static double finishTimer = 0;
    finishTimer += deltaTime;
    if (finishTimer > 5.0) {
      glfwSetWindowShouldClose(window, true);
    }
    break;
  }
}

void Scene::drawOvalTrack() {
  int segments = 64;

  // Pista (grigio scuro)
  glColor3f(0.25f, 0.25f, 0.3f);
  glBegin(GL_QUAD_STRIP);
  for (int i = 0; i <= segments; ++i) {
    float angle = (float)i / segments * 2.0f * M_PI;
    float cosA = cos(angle);
    float sinA = sin(angle);

    float outerX = cosA * (trackRadiusX + 4.0f);
    float outerZ = sinA * (trackRadiusZ + 4.0f);
    float innerX = cosA * (trackRadiusX - 4.0f);
    float innerZ = sinA * (trackRadiusZ - 4.0f);

    glNormal3f(0, 1, 0);
    glVertex3f(outerX, 0.0f, outerZ);
    glVertex3f(innerX, 0.0f, innerZ);
  }
  glEnd();

  // Linee divisorie corsie (bianche tratteggiate)
  glColor3f(1.0f, 1.0f, 1.0f);
  glLineWidth(2.0f);

  for (int laneOffset = -1; laneOffset <= 1; laneOffset += 2) {
    glBegin(GL_LINES);
    for (int i = 0; i < segments; i += 2) {
      float angle1 = (float)i / segments * 2.0f * M_PI;
      float angle2 = (float)(i + 1) / segments * 2.0f * M_PI;

      float x1 = cos(angle1) * (trackRadiusX + laneOffset * laneWidth);
      float z1 = sin(angle1) * (trackRadiusZ + laneOffset * laneWidth);
      float x2 = cos(angle2) * (trackRadiusX + laneOffset * laneWidth);
      float z2 = sin(angle2) * (trackRadiusZ + laneOffset * laneWidth);

      glVertex3f(x1, 0.02f, z1);
      glVertex3f(x2, 0.02f, z2);
    }
    glEnd();
  }

  // Bordi pista (gialli)
  glColor3f(1.0f, 0.8f, 0.0f);
  glLineWidth(4.0f);

  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < segments; ++i) {
    float angle = (float)i / segments * 2.0f * M_PI;
    glVertex3f(cos(angle) * (trackRadiusX + 3.5f), 0.02f,
               sin(angle) * (trackRadiusZ + 3.5f));
  }
  glEnd();

  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < segments; ++i) {
    float angle = (float)i / segments * 2.0f * M_PI;
    glVertex3f(cos(angle) * (trackRadiusX - 3.5f), 0.02f,
               sin(angle) * (trackRadiusZ - 3.5f));
  }
  glEnd();

  // Centro pista (erba verde)
  glColor3f(0.2f, 0.6f, 0.2f);
  glBegin(GL_TRIANGLE_FAN);
  glNormal3f(0, 1, 0);
  glVertex3f(0.0f, -0.01f, 0.0f);
  for (int i = 0; i <= segments; ++i) {
    float angle = (float)i / segments * 2.0f * M_PI;
    glVertex3f(cos(angle) * (trackRadiusX - 4.5f), -0.01f,
               sin(angle) * (trackRadiusZ - 4.5f));
  }
  glEnd();
}

void Scene::drawStartFinishLine() {
  float innerRadius = trackRadiusX - 3.5f;
  float outerRadius = trackRadiusX + 3.5f;
  float trackWidthHere = outerRadius - innerRadius;

  float squareSize = 0.7f;
  int numSquaresRadial = static_cast<int>(trackWidthHere / squareSize);
  int numSquaresTangent = 2;

  for (int i = 0; i < numSquaresRadial; ++i) {
    for (int j = 0; j < numSquaresTangent; ++j) {
      bool isWhite = (i + j) % 2 == 0;
      glColor3f(isWhite ? 1.0f : 0.0f, isWhite ? 1.0f : 0.0f,
                isWhite ? 1.0f : 0.0f);

      float x1 = innerRadius + i * squareSize;
      float x2 = x1 + squareSize;
      float z1 = -squareSize + j * squareSize;
      float z2 = z1 + squareSize;

      glBegin(GL_QUADS);
      glNormal3f(0, 1, 0);
      glVertex3f(x1, 0.01f, z1);
      glVertex3f(x2, 0.01f, z1);
      glVertex3f(x2, 0.01f, z2);
      glVertex3f(x1, 0.01f, z2);
      glEnd();
    }
  }
}

void Scene::render() {
  glClearColor(0.4f, 0.65f, 0.9f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Disegna lo sfondo panoramico PRIMA di tutto (senza lighting)
  drawBackground();

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

  // Luce più diffusa, meno speculare per un look opaco
  GLfloat light_position[] = {0.0f, 30.0f, 15.0f, 1.0f};
  GLfloat light_ambient[] = {0.5f, 0.5f, 0.5f, 1.0f};  // Più ambiente
  GLfloat light_diffuse[] = {0.7f, 0.7f, 0.65f, 1.0f}; // Meno diffusa
  GLfloat light_specular[] = {0.0f, 0.0f, 0.0f, 1.0f}; // Niente speculare
  glLightfv(GL_LIGHT0, GL_POSITION, light_position);
  glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
  glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

  drawOvalTrack();
  drawStartFinishLine();

  // Disegna auto
  for (auto &car : cars) {
    car.draw(trackRadiusX, trackRadiusZ);
  }

  // Semaforo durante countdown
  if (currentState == COUNTDOWN) {
    glPushMatrix();
    glTranslatef(trackRadiusX + 5.0f, 4.0f, 0.0f);

    GLUquadric *quad = gluNewQuadric();

    if (countdownTime > 2.0) {
      glColor3f(1.0f, 0.0f, 0.0f);
    } else if (countdownTime > 1.0) {
      glColor3f(1.0f, 1.0f, 0.0f);
    } else {
      glColor3f(0.0f, 1.0f, 0.0f);
    }

    gluSphere(quad, 0.8f, 16, 16);
    gluDeleteQuadric(quad);

    glPopMatrix();
  }

  glDisable(GL_LIGHTING);
  glDisable(GL_LIGHT0);
  glDisable(GL_COLOR_MATERIAL);

  // Disegna coriandoli se la gara è finita
  if (currentState == FINISHED && !confetti.empty()) {
    glDisable(GL_LIGHTING);
    for (const auto &c : confetti) {
      if (!c.active)
        continue;

      glPushMatrix();
      glTranslatef(c.x, c.y, c.z);
      glRotatef(c.rotation, 0.0f, 1.0f, 0.0f);
      glRotatef(c.rotation * 0.7f, 1.0f, 0.0f, 0.0f);

      glColor3f(c.r, c.g, c.b);

      // Disegna un piccolo quadrato colorato
      float s = c.size;
      glBegin(GL_QUADS);
      glVertex3f(-s, 0, -s);
      glVertex3f(s, 0, -s);
      glVertex3f(s, 0, s);
      glVertex3f(-s, 0, s);
      glEnd();

      glPopMatrix();
    }
  }
}

// Carica la texture di sfondo
bool Scene::loadBackgroundTexture(const std::string &path) {
  int width, height, channels;
  unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 4);

  if (!data) {
    std::cerr << "Errore caricamento sfondo: " << path << std::endl;
    return false;
  }

  glGenTextures(1, &backgroundTexture);
  glBindTexture(GL_TEXTURE_2D, backgroundTexture);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, data);

  stbi_image_free(data);

  std::cout << "Sfondo caricato: " << path << " (" << width << "x" << height
            << ")" << std::endl;
  return true;
}

// Disegna lo sfondo come immagine 2D a schermo intero
void Scene::drawBackground() {
  if (!backgroundLoaded)
    return;

  // Salva le matrici correnti
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
  glOrtho(0, 1, 0, 1, -1, 1); // Coordinate normalizzate 0-1

  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();

  glDisable(GL_LIGHTING);
  glDisable(GL_DEPTH_TEST);

  glEnable(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, backgroundTexture);

  glColor3f(1.0f, 1.0f, 1.0f);

  // Disegna un quad a schermo intero
  glBegin(GL_QUADS);
  glTexCoord2f(0.0f, 1.0f);
  glVertex2f(0.0f, 0.0f);
  glTexCoord2f(1.0f, 1.0f);
  glVertex2f(1.0f, 0.0f);
  glTexCoord2f(1.0f, 0.0f);
  glVertex2f(1.0f, 1.0f);
  glTexCoord2f(0.0f, 0.0f);
  glVertex2f(0.0f, 1.0f);
  glEnd();

  glDisable(GL_TEXTURE_2D);
  glEnable(GL_DEPTH_TEST);

  // Ripristina le matrici
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
  glPopMatrix();
}