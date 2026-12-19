# Тайна старого наследства

Оконный квест для Windows x64. Для сборки нужны Visual Studio 2022 с C++, CMake 3.21 или новее и доступ к NuGet для загрузки SDK WebView2.

## Запуск в CLion на Windows x64

1. Установите Visual Studio 2022 или Build Tools с компонентами «Разработка классических приложений на C++», MSVC x64 и Windows SDK. Для окна игры нужен Microsoft Edge WebView2 Runtime.
2. Распакуйте проект целиком. В CLion через **File → Open** откройте папку с CMakeLists.txt.
3. В профиле Debug с генератором Ninja проект сам ищет установленный MSVC x64, даже если по умолчанию выбран MinGW. Дождитесь загрузки SDK WebView2 с NuGet и завершения настройки CMake.
4. Выберите **Inheritance** со значком приложения и нажмите **Run** (Shift+F10). Цель QuestTests запускает проверки.

### Если CMake не нашёл MSVC или проект уже открывали с MinGW

В **Settings → Build, Execution, Deployment → Toolchains** добавьте Visual Studio с архитектурой amd64. В разделе **CMake** выберите этот Toolchain для профиля Debug. Примените изменения и выполните **Tools → CMake → Reset Cache and Reload Project**.

Автоматический поиск не устанавливает программы и не меняет глобальные настройки CLion. При использовании собственного CMake toolchain file настройте MSVC в нём.

## Сборка из терминала с Visual Studio 2022

~~~powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

Запустите build/game/Release/Inheritance.exe. Нужен WebView2 Runtime. Переносите папку Release целиком. Сохранения находятся в %LOCALAPPDATA%\ArcaneShop.

## Устройство проекта

- src/Game.cpp и src/Exploration.cpp отвечают за ход игры. Персонажи, предметы и локации описаны в отдельных классах. В инвентаре используются обычные массивы.
- src/Session.cpp читает и записывает файлы, восстанавливает старые партии и передаёт состояние игры интерфейсу. Здесь используются файловые и строковые потоки и std::filesystem.
- windows/main.cpp создаёт окно Win32 и подключает WebView2. Системные обозначения Windows, включая WINAPI и CALLBACK, приходят из заголовков SDK.
- interface, assets и voices содержат интерфейс, иллюстрации и озвучку. Эти папки нужны для запуска.
- tests/game_test.cpp проверяет маршруты, недопустимые действия, настройки и сохранения во временной папке.

Для переноса готовой игры скопируйте содержимое build/game/Release вместе с WebView2Loader.dll и тремя папками ресурсов.
