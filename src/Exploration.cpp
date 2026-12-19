#include "Game.h"

// Эти сцены занимают один ход игрока. Выход из локации закрывает осмотр,
// но сохраняет найденные подсказки, положение колец и ход ритуала.
std::string Game::nextStep() const
{
    if (chapter == LetterRead)
    {
        if (mode == Bottles)
            return "Найдите зелье невидимости по отражению.";
        if (mode == Clock)
            return "Запомните время и вернитесь к прилавку.";
        if (!clockSeen && !stocked)
            return "Осмотрите часы и разберите флаконы в любом порядке.";
        if (!clockSeen)
            return "Осмотрите часы под прилавком.";
        if (!stocked)
            return "Разберите два флакона в лавке.";
        return "Впустите первую покупательницу.";
    }
    if (chapter == Customer && !confided)
        return "Узнайте, что случилось с ведьмой и её котом.";
    if (chapter == Ingredient && !metWizard)
        return "Впустите волшебника, который принёс кристалл.";
    if (current != Shop && (chapter == Deal || (chapter == Ingredient && !metWizard)))
        return "Вернитесь в магазин. У двери ждёт гость.";
    if (chapter == Deal && !admitted)
        return "Приоткройте дверь и узнайте, кто пришёл за кристаллом.";
    if (freedWolf && notes[1] && !has(Amulet) && !favor && mode == Merchant)
        return "Покажите путнику запись, найденную у ручья.";
    if (mode == Merchant)
        return "Выберите товар или вернитесь к прилавку.";
    if (mode == Tracks)
        return "Узнайте, откуда доносится звон цепи.";
    if (mode == Flowers)
        return "Сравните три растения. Ищите росу с изнанки листа.";
    if (mode == Clasp)
        return "Поверните кольца по надписи. Читайте знаки слева направо.";
    if (mode == Chest)
        return "Выберите знак на замке. Подсказка есть в первом письме.";
    if (mode == Infusion)
        return "Сверьтесь с рецептом в книге. Что нужно сохранить на листьях?";
    if (current == Forest && !wolfGone)
        return "Найдите способ пройти мимо стража переправы.";
    if (current == Forest && !has(Herb) && !has(Elixir) && (chapter == Ingredient || has(Book)))
        return identified ? "Соберите лунную траву у ручья."
                          : "Осмотрите поляну и найдите лунную траву.";
    if (current == Forest && !notes[1] && chapter == Final)
        return "Проверьте камень у ручья. Там спрятана запись Агаты.";
    if (current == Secret && ritual < 3)
        return "Восстановите порядок трёх знаков на алтаре.";
    return {};
}

bool Game::explorationScene(Scene &s) const
{
    if (current == Shop && chapter == LetterRead)
    {
        if (mode == Clock)
        {
            s.speaker = "Часы Агаты";
            s.portrait = "clock";
            s.text = "Обе стрелки замерли на двенадцати. За окном ночь. Вместо маятника под стеклом "
                     "качается крошечный месяц.";
            s.add("back", "Запомнить время");
        }
        else if (mode == Bottles)
        {
            s.speaker = "Два флакона";
            s.portrait = "bottles";
            s.text = "Этикетки отклеились. В лиловом стекле отражается пламя свечи. В синем нет даже "
                     "моего отражения. Где зелье невидимости?";
            s.add("violet", "В лиловом");
            s.add("blue", "В синем");
            s.add("back", "Отложить флаконы");
        }
        else
        {
            s.speaker = "Перед открытием";
            s.text = clockSeen && stocked ? "Всё готово. За стеклом скребётся кот. Его хозяйка стучит в "
                                            "дверь согнутой ручкой зонта."
                     : stocked ? "Флаконы подписаны. Из-под прилавка доносится тиканье. Странно, ведь "
                                 "часы давно не заводили."
                     : clockSeen ? "Полночь. Пора разобраться с товаром. На прилавке стоят два флакона, "
                                   "а этикетки лежат отдельно."
                                 : "Чтобы дождаться волшебника, надо открыть лавку. Сначала проверю "
                                   "часы и подпишу флаконы. Нельзя перепутать лекарства.";
            if (!clockSeen)
                s.add("clock", "Осмотреть часы");
            if (!stocked)
                s.add("bottles", "Разобрать флаконы");
            if (clockSeen && stocked)
                s.add("welcome", "Открыть лавку");
            s.add("letter", "Перечитать записку");
        }
    }
    else if (current == Shop && chapter == Customer && !confided)
    {
        s.speaker = "Ведьма";
        s.portrait = "witch";
        s.text = location(Shop).explore(0).interact();
        s.add("passenger", "Кого вы прячете?");
        s.add("paw", "Осмотреть лапу кота");
    }
    else if (current == Shop && chapter == Ingredient && !metWizard)
    {
        s.speaker = "У порога";
        s.text = savedCat ? "Кот снова ступает на больную лапу. «В лесу он укажет вам тропу», — обещает "
                            "ведьма, отсчитывая пятнадцать монет. За дверью стукнул посох."
                 : friendly ? "Ведьма оставляет тридцать монет. «Назовите путнику моё имя, он уступит "
                              "амулет за полцены». За дверью ждёт старик с посохом."
                            : "Ведьма подхватывает кота и уходит под дождь. В дверях она пропускает "
                              "седого старика. Тот ждёт приглашения.";
        s.add("wizard", "Впустить старика");
        s.add("letter", "Свериться с запиской");
    }
    else if (current == Shop && chapter == Deal && !admitted)
    {
        s.speaker = "Третий стук";
        s.portrait = "crystal";
        s.text = rune ? "Чернила на кристалле высохли. Волшебник оставил двадцать монет и вышел через "
                        "чёрный ход. В дверь стучат, но за стеклом никого."
                      : "Волшебник ушёл. Кристалл лежит на ладони без единой руны. В стекле двери "
                        "отражается чей-то чёрный плащ.";
        s.add("admit", "Приоткрыть дверь");
        s.add("letter", "Вспомнить слова Агаты");
    }
    else if (mode == Tracks)
    {
        s.speaker = "Звон у воды";
        s.portrait = "wolf";
        s.text = "Зверь рвётся вперёд, звякает цепь, и он снова падает у дуба. Между корнями "
                 "поблёскивает металл.";
        s.add("trace", "Проследить за цепью");
        s.add("back", "Отступить");
    }
    else if (mode == Flowers)
    {
        s.speaker = "Травы у ручья";
        s.portrait = "flowers";
        s.text = "На дощечке вырезано «У лунной травы дождь идёт снизу вверх». На каком кусте капли "
                 "держатся вопреки тяжести?";
        s.add("firstLeaf", "Роса сверху");
        s.add("dewleaf", "Под листьями");
        s.add("dryLeaf", "Сухие листья");
        s.add("back", "Отойти");
    }
    else if (mode == Clasp)
    {
        s.speaker = "Застёжка книги";
        s.portrait = "clasp";
        s.text = "«Сначала зажглась одинокая звезда. За ней взошёл месяц. На рассвете их сменило "
                 "солнце». Поверните три кольца слева направо.";
        for (int i = 0; i < 3; i++)
            s.puzzle += char('0' + rings[i]);
        s.add("ring0", "Левое кольцо");
        s.add("ring1", "Среднее кольцо");
        s.add("ring2", "Правое кольцо");
        s.add("book", "Открыть книгу");
        s.add("back", "Отложить");
    }
    else if (mode == Infusion)
    {
        s.speaker = "У котла";
        s.portrait = "herb";
        s.text = "Пар прогрел медную чашу. На листьях дрожат прозрачные капли. Как подготовить траву? "
                 "Рецепт можно прочитать в книге справа.";
        s.add("dry", "Подсушить у огня");
        s.add("dew", "Сохранить росу");
        s.add("back", "Отойти от котла");
    }
    else if (current == Secret && ritual < 3)
    {
        s.speaker = "Три гнезда";
        s.portrait = "ritual";
        s.puzzle = std::to_string(ritual);
        const char *lines[] = {
            "Пепел скрывает печать на алтаре. Сквозь него проступают слова «Сперва смой пепел. Потом "
            "впусти свет. Лишь тогда поверни ключ».",
            "Зелье смыло пепел. Под ним видны грани пустого гнезда. Надпись гласит «Впусти свет».",
            "Кристалл осветил замочную скважину. Осталось разбудить Сердце."};
        s.text = lines[ritual];
        s.add("keySlot", "Ключ");
        if (ritual < 2)
            s.add("lightSlot", "Кристалл");
        if (ritual == 0)
            s.add("washSlot", "Зелье печати");
        s.add("workshop", "Отойти от алтаря");
    }
    else
        return false;
    return true;
}

bool Game::explore(const std::string &id)
{
    if (id == "clock")
    {
        clockSeen = true;
        mode = Clock;
    }
    else if (id == "bottles")
        mode = Bottles;
    else if (id == "violet")
        notice = "В лиловом стекле видно пламя. Это зелье восстановления.";
    else if (id == "blue")
    {
        stocked = true;
        mode = Normal;
        notice = "Верно. Теперь у каждого флакона своя этикетка.";
    }
    else if (id == "passenger" || id == "paw")
    {
        confided = true;
        checkedPaw = id == "paw";
    }
    else if (id == "wizard")
    {
        metWizard = true;
        places[Forest].unlock();
    }
    else if (id == "admit")
        admitted = true;
    else if (id == "listen")
        mode = Tracks;
    else if (id == "trace")
    {
        heardChain = true;
        mode = Normal;
    }
    else if (id == "freeWolf")
    {
        wolfGone = freedWolf = true;
        notice = "Ошейник упал в воду. Страж больше не преграждает путь.";
    }
    else if (id == "favor")
    {
        player.bag().addItem(Amulet);
        favor = true;
        notice = "Путник узнал почерк Агаты и вернул амулет бесплатно.";
    }
    else if (id == "search")
        mode = Flowers;
    else if (id == "firstLeaf" || id == "dryLeaf")
        notice = "Свет погас. Проверьте, где на листьях держится роса.";
    else if (id == "dewleaf")
    {
        identified = true;
        mode = Normal;
        notice = "Капли не падают. Вы нашли лунную траву!";
    }
    else if (id == "clasp")
        mode = Clasp;
    else if (id == "ring0" || id == "ring1" || id == "ring2")
    {
        int &ring = rings[id.back() - '0'];
        ring = (ring + 1) % 3;
    }
    else if (id == "book")
    {
        if (rings[0] == 2 && rings[1] == 1 && rings[2] == 0)
            return false;
        notice = "Застёжка не поддаётся. Прочитайте надпись слева направо.";
    }
    else if (id == "dry")
        notice = "Капля зашипела и испарилась. В книге есть указание про росу.";
    else if (id == "dew")
        mode = Cauldron;
    else if (id == "washSlot" || id == "lightSlot" || id == "keySlot")
    {
        const char *order[] = {"washSlot", "lightSlot", "keySlot"};
        if (id == order[ritual])
            ++ritual;
        else
            notice =
                ritual == 0 ? "Под слоем пепла не видно гнёзд." : "В темноте ключом не попасть в замок.";
    }
    else
        return false;
    return true;
}
