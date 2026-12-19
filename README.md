# Магазин необычных вещей — Тайна старого наследства

Сюжетный квест для Windows x64. Вы получаете в наследство лавку Агаты. Исследуйте пять локаций, решайте головоломки и выберите, кому доверить кристалл. В игре есть озвучка, автосохранение и четыре концовки.

**Уже видите ошибку «Select a Windows x64 MSVC toolchain for the game»?** Переходите к [шагу 3](#setup). Заново скачивать проект не нужно.

## 1. Что установить

В архиве с GitHub лежит исходный код. При первом запуске CLion соберёт из него игру. Для этого потребуется интернет.

- Установите [CLion](https://www.jetbrains.com/clion/download/).
- Если Visual Studio 2022 уже установлена, откройте **Visual Studio Installer → Изменить**. Если её нет, достаточно [Build Tools для Visual Studio](https://visualstudio.microsoft.com/ru/downloads/).
- В установщике выберите **Разработка классических приложений на C++** (Desktop development with C++). Проверьте, что отмечены **MSVC для x64/x86** и **Windows 10 SDK** или **Windows 11 SDK**. Завершите установку и перезапустите CLion.
- Для окна игры нужен [Microsoft Edge WebView2 Runtime](https://developer.microsoft.com/microsoft-edge/webview2/). Если он уже установлен, пропустите этот шаг.

Всё дальнейшее можно делать в CLion. От Visual Studio игре нужен компилятор MSVC.

## 2. Какую папку открыть

1. На странице репозитория нажмите **Code → Download ZIP**.
2. Щёлкните правой кнопкой по архиву и выберите **Извлечь всё**.
3. В CLion выберите **File → Open**. Откройте папку, где рядом лежат **CMakeLists.txt**, **src** и **windows**. Если получились две папки Mystery-of-Inheritance-main одна внутри другой, выберите внутреннюю.

~~~text
Mystery-of-Inheritance-main/   ← откройте эту папку
├── CMakeLists.txt
├── README.md
├── assets/
├── interface/
├── src/
├── tests/
├── voices/
└── windows/
~~~

<a id="setup"></a>
## 3. Как исправить ошибку MSVC в CLion

Если внизу в окне CMake уже появились **Configuring done** и **Generating done**, переходите к шагу 4. Если видите красную ошибку, выполните обе части этого шага.

### А. Проверьте, что CLion видит компилятор

1. Нажмите **Ctrl + Alt + S** или откройте **File → Settings**.
2. Слева выберите **Build, Execution, Deployment → Toolchains**.
3. Выберите **Visual Studio**. Если её нет в списке, нажмите **+ → Visual Studio**.
4. Выберите архитектуру **amd64** (x64). Дождитесь, пока CLion обнаружит **cl.exe**. Если компилятор не найден, проверьте компоненты из шага 1.

### Б. Выберите этот компилятор для игры

Даже если Visual Studio уже есть в списке Toolchains, для проекта всё ещё может быть выбран MinGW.

1. В том же окне настроек слева откройте **Build, Execution, Deployment → CMake**.
2. Выберите профиль **Debug**. Проверьте, что стоит галочка **Enable profile**.
3. Выставьте значения из таблицы.

| Поле | Что выбрать |
| --- | --- |
| Build type | Debug |
| Toolchain | **Visual Studio** |
| Generator | **Ninja** |

4. Нажмите **Apply → OK**. Профиль может переименоваться в **Debug-Visual Studio**.
5. Если ранее была ошибка, в главном меню выберите **Tools → CMake → Reset Cache and Reload Project**. Это очистит кеш сборки. Игровые сохранения останутся на месте.
6. Дождитесь загрузки SDK WebView2 с NuGet. Когда в окне CMake появятся **Configuring done** и **Generating done**, можно запускать игру.

Менять настройки остальных проектов не нужно. [Справка JetBrains по настройке CLion в Windows](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-windows.html).

## 4. Как запустить игру

1. На верхней панели CLion выберите профиль **Debug** или **Debug-Visual Studio**.
2. В соседнем списке выберите **Inheritance** со значком приложения. Если таких пунктов два, выберите тот, рядом с которым доступен зелёный треугольник ▶.
3. Нажмите **▶ Run** или **Shift + F10**. После сборки откроется главное меню игры.

В следующий раз достаточно открыть тот же проект и нажать **Run**.

## Если игра не запускается

| Что видно в CLion | Что делать |
| --- | --- |
| Select a Windows x64 MSVC toolchain for the game | Выберите Visual Studio и Ninja по [шагу 3](#setup). С генератором MinGW Makefiles автопоиск MSVC не запускается. |
| The CXX compiler identification is GNU или путь к mingw/bin/c++.exe | CLion выбрал MinGW. Проверьте поле Toolchain именно в разделе CMake и сбросьте кеш. После чистой настройки в журнале должен появиться MSVC. |
| Add Configuration, серая кнопка Run или This file does not belong to any project target | Проверьте папку из шага 2 и первую красную ошибку в окне CMake. Game.cpp уже включён в проект. Добавлять его через Fix или вручную создавать конфигурацию запуска не нужно. |
| Ошибка загрузки WebView2 | Проверьте доступ к api.nuget.org и выберите Tools → CMake → Reload CMake Project. |
| Запустились тесты | На верхней панели выберите Inheritance вместо QuestTests. |

## Сохранения и перенос игры

Чтобы найти сохранения, нажмите **Win + R**, введите `%LOCALAPPDATA%\ArcaneShop` и нажмите Enter.

После сборки игру можно запускать без CLion. В папке сборки откройте `game/Debug` или `game/Release`. Переносите эту папку целиком. Рядом с `Inheritance.exe` должны остаться `WebView2Loader.dll`, `assets`, `interface` и `voices`.

## Сборка и тесты через терминал

Если вы уже запустили игру из CLion, этот раздел можно пропустить. Для Visual Studio 2022 и CMake 3.21 или новее выполните команды из папки с CMakeLists.txt.

~~~powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

Игра будет в `build/game/Release/Inheritance.exe`. Тесты проверяют четыре концовки, инвентарь, недоступные действия и загрузку сохранений.
