# AgriTelemetry HMI (C++17 / Qt6 QML)

Terminal de telemetria e diagnóstico embarcado em **C++17** e **Qt6 (QML / Qt Quick)** para simulação de aquisição de sensores em tempo real, estado de operação e alertas em plataformas Linux.

## Arquitetura e Destaques Técnicos
- **Separação de responsabilidades:** `TelemetryController` (`QObject` + `Q_PROPERTY`) gerencia o estado e a lógica em C++17, enquanto `Main.qml` renderiza a interface de forma declarativa.
- **Concorrência *thread-safe*:** *Worker thread* dedicada em `std::thread` executa a aquisição periódica a 20 Hz e despacha atualizações para a thread da UI via `QMetaObject::invokeMethod` com `Qt::QueuedConnection`.
- **Ciclo de vida determinístico (RAII):** Encerramento seguro da *thread* no destrutor usando `std::atomic<bool>` e `join()`.
- **Build com CMake:** Configurado com CMake (`qt_add_executable` e `qt_add_qml_module`).

## Como Compilar e Executar (Linux)
```bash
sudo apt update
sudo apt install -y build-essential cmake qt6-base-dev qt6-declarative-dev \
  qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/agri_hmi

Nota em ambientes X11 / WSL: Caso o compositor Wayland não esteja disponível, execute com:

Nota em ambientes X11 / WSL: Caso o compositor Wayland não esteja disponível, execute com:


