#include "Game.h"
#include "MagicItem.h"
#include <stdexcept>

namespace
{
const NPC witch("Ведьма", "первая покупательница",
                "Из-под плаща ведьмы выглядывает хромой кот. «Дайте мне зелье невидимости. До рассвета "
                "нужно провести кое-кого через лес. Тридцать золотых устроят?»",
                "Решите, как поступить с просьбой ведьмы.");
const NPC wizard("Волшебник", "друг прежнего владельца",
                 "Я обещал Агате вернуть вам кристалл. Принесите пучок лунной травы. Её соком я начерчу "
                 "руну, и тень не тронет вас у тайной двери.",
                 "Найдите лунную траву в лесу или у путешественника.");
const NPC stranger("Незнакомец", "человек в чёрном плаще",
                   "Слышите, как звенит кристалл? Отдайте его мне. Сто золотых, и вам больше никогда не "
                   "придётся слышать этот звук.",
                   "Решите, оставить кристалл себе или продать его.");
const NPC merchant("Путешественник", "странствующий торговец",
                   "Агата оставила у меня свои амулеты. Один убережёт вас от беды, но рассыплется. А "
                   "если донесёте его до алтаря, сможете сменить Агату.");
const NPC guardian("Агата", "страж тайной комнаты",
                   "Я Агата. Брат остановил время, и его тень ожила. Она приходила к тебе за "
                   "кристаллом. Я запечатала сердце брата за этой дверью, чтобы спасти город.");
const NPC wolf("Оборотень", "страж леса",
               "У ручья хрустнула ветка. Из тумана выступил оборотень. Он рвётся к вам, но цепь на его "
               "шее натягивается и не пускает дальше.");
void speak(Scene &scene, const Character &who, std::string portrait)
{
    scene.speaker = who.title();
    scene.text = who.interact();
    scene.portrait = portrait;
}
} // namespace

void Scene::add(std::string id, std::string label)
{
    if (count >= 6)
        throw std::out_of_range("Слишком много действий");
    choices[count++] = {id, label};
}

Game::Game()
    : player("Наследник"),
      places{{"Магазин",
              "За окном темнеет. Под прилавком тикают часы, хотя обе стрелки стоят на полуночи."},
             {"Склад",
              "На книге и сундуке герб Агаты. В книге указан путь в мастерскую. В сундуке лежит ключ от "
              "тайной двери.",
              true},
             {"Магический лес",
              "У ручья светятся цветы лунной травы. Между корнями старого дуба виднеется камень с "
              "фамильным гербом.",
              true},
             {"Мастерская",
              "У котла лежит дневник Агаты. За стеной слышны удары сердца. Зелье из старинной книги "
              "поможет найти замок в стене.",
              true},
             {"Тайная комната",
              "В гранях Сердца вы видите Льва. Разбейте Сердце, и Агата станет свободна, но Лев "
              "погибнет. Займите её место, и вы спасёте обоих.",
              true}}
{
    places[Shop].addCharacter(&witch);
    places[Shop].addCharacter(&wizard);
    places[Shop].addCharacter(&stranger);
    places[Shop].addCharacter(&merchant);
    places[Forest].addCharacter(&wolf);
    places[Workshop].addCharacter(&guardian);
}

const Location &Game::location(int index) const
{
    if (index < 0 || index >= PlaceCount)
        throw std::out_of_range("Нет такой локации");
    return places[index];
}

bool Game::found(int i) const
{
    if (i < 0 || i >= 3)
        throw std::out_of_range("Нет такой записи");
    return notes[i];
}

bool Game::ready() const
{
    return chapter >= Mystery && has(Key) && has(Crystal) && has(Elixir);
}

bool Game::canInherit() const
{
    return ready() && notes[1] && notes[2] && has(Amulet);
}

// В журнал попадают только сведения, которые уже доступны в этой партии.
std::string Game::summary() const
{
    if (ending != Playing)
        return showMenu().text;
    if (chapter == Arrival)
        return "Вы унаследовали лавку Агаты. В полночь часы забили снова и снова. В конверте с "
               "завещанием лежит её письмо.";
    if (chapter == LetterRead)
        return "Агата жива и ждёт под лавкой. Печать слабеет. Чтобы попасть к ней, нужен кристалл. "
               "Волшебник принесёт его, когда лавка откроется.";
    if (chapter == Customer)
    {
        if (!confided)
            return "Ведьма просит зелье невидимости, чтобы до рассвета провести кого-то через лес. "
                   "Из-под её плаща выглядывает хромой кот.";
        return "Страж у переправы ранил кота ведьмы. Можно продать ей зелье невидимости, чтобы они "
               "прошли незамеченными, или вылечить кота.";
    }
    if (chapter == Ingredient)
    {
        if (!metWizard)
            return "За дверью ждёт старик с посохом. В письме Агата обещала, что волшебник принесёт "
                   "кристалл.";
        return "Кристалл откроет склад. Соком лунной травы волшебник нанесёт на него руну. Она защитит "
               "вас от тени у тайной двери.";
    }
    if (chapter == Deal)
    {
        if (!admitted)
            return "Кристалл у вас. Агата просила беречь его от человека в чёрном плаще. В дверь стучат "
                   "в третий раз.";
        if (asked)
            return "Лев говорит, что кристалл вернёт ему человеческий облик. Агата предупреждала, что в "
                   "его руках камень разрушит печать.";
        return "Незнакомец из письма предлагает сто монет за кристалл. Прежде чем ответить, спросите, "
               "зачем ему камень.";
    }
    if (chapter == Final)
        return "Агата охраняла сердце Льва, чтобы его тень не захватила город. Разбив Сердце, вы "
               "освободите только Агату. Чтобы спасти обоих, нужны три записи и амулет.";
    if (notes[2] || heardStory)
        return "Брат Агаты остановил время. Его тень ожила и пришла за кристаллом. Агата запечатала "
               "сердце брата и с тех пор не может покинуть свой пост.";
    if (!has(Book))
        return "Брат Агаты не получил кристалл. Камень открыл склад. В книге спрятан план мастерской, в "
               "сундуке — ключ от тайной двери.";
    return "Книга открыла путь в мастерскую под лавкой. Зелье проявит замок в стене, а золотой ключ "
           "откроет дверь.";
}

std::string Game::history() const
{
    if (chapter == Arrival)
        return "Вы вошли в лавку ровно в полночь.";
    if (chapter <= Customer)
    {
        std::string log = "Вы нашли письмо Агаты.";
        if (clockSeen)
            log += " Часы остановились в полночь.";
        if (stocked)
            log += " Вы подписали флаконы.";
        return log;
    }
    std::string log = friendly   ? "Вы продали ведьме зелье. Путник даёт скидку на амулет."
                      : savedCat ? "Вы вылечили кота ведьмы. Он знает обходную тропу."
                                 : "Ведьма ушла без зелья.";
    if (freedWolf)
        log += " Вы освободили стража.";
    if (has(Amulet))
        log += " У вас есть амулет Агаты.";
    else if (freedWolf && notes[1] && !favor)
        log += " Покажите записку путнику в лавке.";
    if (chapter >= Deal)
        log += rune ? " На кристалле есть защитная руна." : " Вы взяли кристалл без руны.";
    if (asked || notes[2] || chapter == Final)
        log += " Незнакомца зовут Лев. Это брат Агаты.";
    else if (chapter >= Mystery)
        log += " Незнакомец в чёрном плаще — брат Агаты.";
    if (ending == Curse)
        log += " Вы продали кристалл незнакомцу.";
    if (chapter >= Mystery)
        log += " Вы сохранили кристалл и открыли склад.";
    if (has(Key))
        log += " Ключ найден.";
    if (has(Elixir))
        log += " Зелье печати готово.";
    return log;
}

std::string Game::objective() const
{
    if (ending != Playing)
        return "История завершена.";
    if (chapter == Arrival)
        return "Распечатайте письмо Агаты на прилавке.";
    std::string step = nextStep();
    if (!step.empty())
        return step;
    if (mode == Oath)
        return "Вспомните, что показывали часы под прилавком.";
    if (mode == Cauldron)
        return "Сверьте цвет пара с рецептом в книге справа.";
    if (mode == Echo)
        return asked || notes[2] ? "Назовите имя брата Агаты или отдайте жизнь."
                                 : "Имя тени есть в дневнике у котла. Можно отступить.";
    if (mode == Sale)
        return "Решите, продать лавку или продолжить поиски.";
    if (mode == Past)
        return "Вернитесь к тайной двери или к котлу.";
    if (chapter == Customer)
        return witch.giveQuest();
    if (chapter == Ingredient)
        return has(Herb) ? "Отнесите лунную траву волшебнику в магазин." : wizard.giveQuest();
    if (chapter == Deal)
        return stranger.giveQuest();
    if (!has(Book))
        return "Откройте старинную книгу на складе.";
    if (!has(Key))
        return "Найдите золотой ключ в сундуке на складе.";
    if (!has(Elixir))
        return has(Herb) ? "Сварите зелье печати в мастерской по рецепту из книги."
                         : "Соберите пучок лунной травы для зелья печати в лесу.";
    if (chapter == Mystery)
        return mode == Guardian ? "Откройте тайную дверь с помощью зелья и ключа."
                                : "Позовите Агату в мастерской, чтобы открыть тайную дверь.";
    if (current != Secret)
        return "Вернитесь к алтарю в тайной комнате.";
    return canInherit() ? "Решите, разбить Сердце или занять место Агаты."
                        : "Решите судьбу Сердца. Ещё можно найти способ спасти обоих.";
}

void Game::shopScene(Scene &s) const
{
    if (chapter == Arrival)
    {
        s.speaker = "Письмо нотариуса";
        s.portrait = "letter";
        s.text = "По завещанию вашей родственницы Агаты лавка теперь принадлежит вам. К завещанию "
                 "приложено письмо. На конверте знакомый почерк.";
        s.add("unseal", "Распечатать письмо");
    }
    else if (mode == Oath)
    {
        speak(s, wizard, "wizard");
        s.text = "Без травы я отдам вам кристалл без руны. Докажите, что вы наследник. В котором часу "
                 "остановились часы в лавке?";
        s.add("midnight", "В полночь");
        s.add("noon", "В полдень");
        s.add("back", "Вернуться за травой");
    }
    else if (mode == Sale)
    {
        s.speaker = "Письмо нотариусу";
        s.text = "Достаточно одной подписи, чтобы продать лавку и уехать утренним поездом. Вернуться "
                 "сюда уже не получится.";
        s.add("sellShop", "Подписать договор");
        s.add("back", "Остаться");
    }
    else if (mode == Merchant)
    {
        speak(s, places[Shop].explore(3), "merchant");
        if (!traded && (chapter == Ingredient || !has(Elixir)) && player.bag().count(Herb) < 2)
        {
            if (has(Heal))
                s.add("trade", "Обменять зелье на траву");
            s.add("buyHerb", "Трава за 15 монет");
        }
        if (!favor && freedWolf && notes[1] && !has(Amulet))
        {
            s.text = "Ты снял цепь со стража? Когда-то он спас мне жизнь. Покажи, что Агата оставила "
                     "под камнем.";
            s.add("favor", "Показать записку");
        }
        else if (!has(Amulet))
            s.add("buyAmulet", friendly ? "Амулет за 20 монет" : "Амулет за 40 монет");
        if (!has(Heal))
            s.add("buyHeal", "Зелье за 15 монет");
        if (!s.count)
            s.text = "Пожалуй, всё нужное у вас уже есть. Берегите амулет. Однажды он может спасти не "
                     "только вашу жизнь.";
        s.add("back", "К прилавку");
    }
    else if (chapter == Customer)
    {
        speak(s, places[Shop].explore(0), "witch");
        s.text = checkedPaw ? "Видите след от цепи? Бедняга еле ходит. Может, у вас есть что-нибудь от "
                              "боли? Или всё-таки лучше пройти мимо стража невидимкой?"
                            : "Моего кота. Его ранил страж у переправы. Если пройти незаметно, он нас "
                              "не тронет. А может, вы сможете вылечить лапу?";
        if (has(Invisible))
            s.add("sell", "Невидимость · +30");
        if (has(Heal))
            s.add("offer", "Вылечить кота · +15");
        s.add("refuse", "Отказать");
        s.add("letter", "Перечитать записку");
    }
    else if (chapter == Ingredient)
    {
        speak(s, places[Shop].explore(1), "wizard");
        if (has(Herb))
        {
            s.text = "Да, это она! Один пучок мне для руны. Ещё один понадобится вам для зелья печати. "
                     "Его рецепт Агата оставила на складе.";
            s.add("give", "Передать пучок для руны");
        }
        else
            s.add("forest", "Искать в лесу");
        s.add("merchant", "К путешественнику");
        s.add("skip", "Взять без защиты");
        s.add("sale", "Продать лавку");
    }
    else if (chapter == Deal)
    {
        speak(s, places[Shop].explore(2), "stranger");
        if (asked)
            s.speaker = "Лев, брат Агаты";
        if (asked)
            s.text = "Я Лев, брат Агаты. Триста лет назад она заперла моё сердце под лавкой. От меня "
                     "осталась одна тень. Кристалл разрушит печать. Я снова стану человеком!";
        if (!asked)
            s.add("ask", "Зачем вам кристалл?");
        s.add("keep", "Оставить себе");
        s.add("sellCrystal", "Продать за 100 монет");
    }
    else
    {
        s.text = "Луч из кристалла указывает на открытую дверь склада. В письме Агата упомянула книгу и "
                 "ключ.";
        if (mode == Farewell)
        {
            s.speaker = asked ? "Лев, брат Агаты" : "Брат Агаты";
            s.portrait = "stranger";
            s.text = "Агата предупредила вас обо мне, да? А о том, что я её брат, она тоже написала?";
            s.add("back", "Проводить взглядом");
        }
        else if (has(Book))
            s.text = "Часы всё ещё стоят. На прилавке осталась записка Агаты. Снизу доносится тихий "
                     "стук, словно под полом бьётся сердце.";
        s.add("merchant", "К путешественнику");
        s.add("store", "На склад");
        if (has(Book))
            s.add("workshop", "В мастерскую");
        s.add("sale", "Продать лавку");
    }
}

Scene Game::showMenu() const
{
    Scene s;
    const Location &room = places[current];
    s.speaker = room.title();
    s.text = room.showDescription();
    if (ending != Playing)
    {
        static const char *titles[] = {"",
                                       "Наследие мага",
                                       "Проклятый магазин",
                                       "Новая жизнь",
                                       "Истинный наследник",
                                       "Последняя искра"};
        static const char *stories[] = {
            "",
            "Вы разбили Сердце. Тень исчезла вместе со Львом. Агата свободна, а часы в лавке впервые за "
            "три века пробили час ночи.",
            "Вы продали кристалл. Тень сорвала печать и подчинила себе все двери города. Теперь они "
            "ведут в вашу лавку, а выйти из неё нельзя.",
            "Утренний поезд уносит вас к морю. Спустя год приходит открытка от нового хозяина. На ней "
            "всего два слова — «Кот прижился».",
            "Вы заняли место Агаты. Амулет вернул Льву сердце, и тень исчезла. Брат и сестра свободны. "
            "Теперь вы храните двери между мирами.",
            "Последнее сердце гаснет. Кот остаётся ждать у двери, пока нотариус выводит на конверте имя "
            "следующего наследника."};
        s.speaker = titles[ending];
        s.text = stories[ending];
        s.portrait = ending == Heir ? "guardian" : ending == Curse ? "stranger" : "";
        return s;
    }
    if (explorationScene(s))
        return s;
    if (current == Shop)
        shopScene(s);
    if (current == Store)
    {
        if (mode == Chest)
        {
            s.speaker = "Загадка замка";
            s.text = "На крышке высечено «Я убываю, хотя меня не тратят. Отражаюсь в воде, но не тону». "
                     "Неверный ответ разбудит ловушку.";
            s.add("sun", "Солнце");
            s.add("moon", "Луна");
            s.add("fire", "Огонь");
            if (has(Amulet))
                s.add("ward", "Потратить амулет");
            s.add("back", "Отойти");
        }
        else
        {
            if (!has(Book))
                s.add("clasp", "Осмотреть книгу");
            if (!has(Key))
                s.add("chest", "Осмотреть сундук");
            if (has(Book) && has(Key))
                s.text = "На полу проступили ступени. Из подвала тянет дымом и лавандой. Сундук пуст.";
            else if (has(Book))
                s.text = "Книга открыла лестницу в мастерскую. На сундуке вспыхнули три знака.";
            else if (has(Key))
                s.text = "Под пустым сундуком видна потайная лестница. Книга на столе тихо шелестит "
                         "страницами.";
            if (has(Book))
                s.add("workshop", "В мастерскую");
            s.add("shop", "В магазин");
        }
    }
    if (current == Forest)
    {
        if (!wolfGone)
        {
            speak(s, room.explore(0), "wolf");
            if (heardChain)
            {
                s.text = "Цепь тянется от ошейника к корню дуба. Зверь осторожно подставляет шею. На "
                         "пряжке вырезан герб Агаты.";
                s.add("freeWolf", "Расстегнуть ошейник");
            }
            else
                s.add("listen", "Прислушаться");
            if (savedCat)
            {
                if (!heardChain)
                    s.text = "Оборотень преградил вам путь. Из-за дерева выбежал кот ведьмы. Он трётся "
                             "о вашу ногу и зовёт на тропинку в обход ручья.";
                s.add("cat", "Пойти за котом");
            }
            if (has(Invisible))
                s.add("hide", "Выпить зелье невидимости");
            if (has(Amulet))
                s.add("ward", "Потратить амулет");
            s.add("fight", "Сразиться · −1 жизнь");
            s.add("shop", "Убежать в магазин");
        }
        else
        {
            if (player.bag().count(Herb) < 2)
            {
                if (identified)
                    s.add("gather", "Собрать траву");
                else
                    s.add("search", "Осмотреть поляну");
            }
            if (freedWolf && !notes[1])
                s.text = "Страж осторожно кладёт лапу на камень с гербом Агаты. В щели белеет уголок "
                         "бумаги. За камнем светятся три куста.";
            if (!notes[1])
                s.add("stone", "Заглянуть под камень");
            if (notes[1])
                s.text = freedWolf && !favor && !has(Amulet)
                             ? "Страж скрылся за деревьями. В записке Агата упомянула путника. Стоит "
                               "показать ему находку в лавке."
                             : "Оборотень скрылся за деревьями. По ручью плывут светлячки, освещая "
                               "заросли лунной травы.";
            if (has(Book))
                s.add("workshop", "В мастерскую");
            s.add("shop", "В магазин");
        }
    }
    if (current == Workshop)
    {
        if (mode == Cauldron)
        {
            s.speaker = "Зелье печати";
            s.portrait = "seal";
            s.text = "Над котлом поднимаются три нити пара. Когда снимать зелье с огня? Рецепт в "
                     "старинной книге. Ошибка обожжёт руки и отнимет жизнь.";
            s.add("golden", "Золотая нить");
            s.add("silver", "Серебряная нить");
            s.add("black", "Чёрная нить");
            s.add("back", "Отойти от котла");
        }
        else if (mode == Echo)
        {
            s.speaker = "Голос за дверью";
            s.portrait = "stranger";
            s.text = "На кристалле нет защиты. Тень перехватила ключ и шепчет «Назови меня по имени или "
                     "заплати за вход одной жизнью».";
            if (asked || notes[2])
                s.add("name", "Назвать Льва");
            s.add("price", "Отдать одну жизнь");
            s.add("back", "Вернуться к дневнику");
        }
        else if (mode == Past)
        {
            speak(s, guardian, "guardian");
            s.text = "Брат остановил время, чтобы я не старела. А я уже триста лет не могу отойти от "
                     "этой двери. Займи моё место, и мы оба будем свободны.";
            s.add("guard", "К тайной двери");
            s.add("back", "К котлу");
        }
        else if (mode == Guardian)
        {
            speak(s, room.explore(0), "guardian");
            if (ready())
                s.add("open", "Проявить замок и открыть дверь");
            else if (!has(Key))
                s.text = "Ты нашёл меня. Я Агата. За этой стеной спрятано сердце моего брата. Сначала "
                         "достань золотой ключ из сундука на складе.";
            else if (!has(Herb))
                s.text = "Я Агата. Чтобы увидеть замок на стене, свари зелье печати. Принеси из леса "
                         "пучок лунной травы. Рецепт в старинной книге.";
            else
                s.text = "Я Агата. Ключ у тебя, но замок скрыт чарами. Открой старинную книгу и свари "
                         "зелье печати из лунной травы.";
            s.add("lineage", "Что случилось с братом?");
            s.add("back", "К котлу");
        }
        else
        {
            if (!notes[2])
                s.add("diary", "Прочитать дневник");
            if (has(Elixir))
                s.text = "Котёл остыл. В стекле флакона отражается женщина. Это та же женщина, что на "
                         "портрете над прилавком.";
            if (!has(Elixir))
            {
                if (has(Herb))
                    s.add("brew", "Подготовить траву");
                else
                    s.add("forest", "За травой в лес");
            }
            if (!has(Key))
                s.add("store", "За ключом на склад");
            s.add("guard", "Позвать Агату");
            if (chapter == Final)
                s.add("open", "К алтарю");
        }
    }
    if (current == Secret)
    {
        s.speaker = "Сердце тени";
        s.add("destroy", "Уничтожить Сердце");
        if (canInherit())
            s.add("inherit", "Сменить Агату и спасти обоих");
        else
            s.add("hint", "Как спасти обоих?");
        s.add("touch", "Коснуться · −1 жизнь");
        s.add("workshop", "Отойти от алтаря");
    }
    return s;
}

void Game::moveToLocation(int index)
{
    if (ending != Playing)
        throw std::runtime_error("История уже завершена.");
    if (location(index).isLocked())
    {
        if (index == Store)
            throw std::runtime_error(
                "Дверь склада откроется, когда вы сохраните кристалл после встречи с незнакомцем.");
        if (index == Forest)
            throw std::runtime_error("Сначала примите ведьму, затем впустите волшебника.");
        if (index == Workshop)
            throw std::runtime_error("Старинная книга на складе укажет вход в мастерскую.");
        throw std::runtime_error("Позовите Агату в мастерской. Нужны ключ, кристалл и зелье печати.");
    }
    if (index != current)
        arrivals |= 1u << index;
    current = static_cast<Place>(index);
    mode = Normal;
    notice.clear();
}

void Game::processChoice(const std::string &id)
{
    if (ending != Playing)
        throw std::runtime_error("История уже завершена.");
    if (id == "heal" && has(Heal))
    {
        item(Heal).use(player);
        player.bag().removeItem(Heal);
        notice = "Зелье вернуло одну жизнь.";
        return;
    }
    // До изменения мира проверяем, что действие доступно в текущей сцене.
    const Scene scene = showMenu();
    for (int i = 0; i < scene.count; ++i)
    {
        if (scene.choices[i].id == id)
        {
            notice.clear();
            apply(id);
            checkEnding();
            return;
        }
    }
    throw std::invalid_argument("Это действие сейчас недоступно.");
}

void Game::apply(const std::string &id)
{
    Inventory &bag = player.bag();
    if (explore(id))
        return;
    if (id == "unseal")
    {
        chapter = LetterRead;
        bag.addItem(Letter);
        notes[0] = true;
    }
    else if (id == "welcome")
        chapter = Customer;
    else if (id == "shop")
        moveToLocation(Shop);
    else if (id == "forest")
        moveToLocation(Forest);
    else if (id == "store")
        moveToLocation(Store);
    else if (id == "workshop")
        moveToLocation(Workshop);
    else if (id == "back")
        mode = Normal;
    else if (id == "sale")
        mode = Sale;
    else if (id == "sellShop")
        ending = NewLife;
    else if (id == "letter")
        notice = "В записке упомянут незнакомец в чёрном плаще.";
    else if (id == "sell" || id == "offer" || id == "refuse")
    {
        chapter = Ingredient;

        if (id == "sell")
        {
            bag.removeItem(Invisible);
            player.earn(item(Invisible).price());
            friendly = true;
        }
        else if (id == "offer")
        {
            savedCat = true;
            bag.removeItem(Heal);
            player.earn(item(Heal).price());
        }
    }
    else if (id == "merchant")
        mode = Merchant;
    else if (id == "buyHerb" || id == "trade")
    {
        if (id == "trade")
            bag.removeItem(Heal);
        else
            player.pay(item(Herb).price());
        traded = true;
        bag.addItem(Herb);
        notice = "В сумке появился пучок лунной травы.";
    }
    else if (id == "buyAmulet" || id == "buyHeal")
    {
        Kind k = id == "buyAmulet" ? Amulet : Heal;
        player.pay(k == Amulet && friendly ? 20 : item(k).price());
        bag.addItem(k);
        notice = "Покупка добавлена в инвентарь.";
    }
    else if (id == "skip")
        mode = Oath;
    else if (id == "noon")
        notice = "Волшебник качает головой. За окном стемнело, а стрелки так и не сдвинулись.";
    else if (id == "give" || id == "midnight")
    {
        mode = Normal;
        if (id == "give")
        {
            bag.removeItem(Herb);
            player.earn(20);
            rune = true;
        }
        bag.addItem(Crystal);
        chapter = Deal;
    }
    else if (id == "ask")
        asked = true;
    else if (id == "sellCrystal")
    {
        player.earn(item(Crystal).price());
        bag.removeItem(Crystal);
        ending = Curse;
    }
    else if (id == "keep")
    {
        chapter = Mystery;
        mode = Farewell;
        places[Store].unlock();
        notice = "Кристалл открыл склад. Там вас ждут книга и сундук.";
    }
    else if (id == "book")
    {
        mode = Normal;
        bag.addItem(Book);
        places[Workshop].unlock();
        notice = "Книга открыла вход в мастерскую. Рецепт теперь у вас.";
    }
    else if (id == "chest")
        mode = Chest;
    else if (id == "sun" || id == "fire" || id == "touch")
    {
        player.takeDamage();
        notice = id == "touch" ? "Сердце забрало одну жизнь."
                               : "Вспышка рун отняла одну жизнь. Подумайте ещё.";
    }
    else if (id == "moon" || (id == "ward" && current == Store))
    {
        if (id == "ward")
            bag.removeItem(Amulet);
        bag.addItem(Key);
        mode = Normal;
        notice = id == "moon" ? "Верно! В сундуке спрятан золотой ключ."
                              : "Амулет рассыпался. Вы достали золотой ключ.";
    }
    else if (id == "cat")
    {
        wolfGone = true;
        notice = "Спасённый кот вывел вас к траве. Под камнем что-то блестит.";
    }
    else if (id == "fight" || id == "hide" || id == "ward")
    {
        wolfGone = true;
        if (id == "fight")
        {
            player.takeDamage();
            notice = "Оборотень отступил. Потеряна одна жизнь.";
        }
        else
        {
            bag.removeItem(id == "hide" ? Invisible : Amulet);
            notice =
                id == "hide" ? "Зелье скрыло вас от зверя." : "Амулет вспыхнул и исчез. Путь свободен.";
        }
    }
    else if (id == "stone" || id == "diary")
    {
        notes[id == "stone" ? 1 : 2] = true;
        notice = "Новая запись в журнале.";
    }
    else if (id == "gather")
    {
        bag.addItem(Herb);
        notice = "Собрана лунная трава. В сумке помещаются два пучка.";
    }
    else if (id == "brew")
    {
        if (!has(Herb))
            throw std::runtime_error(
                "Для зелья печати нужен пучок лунной травы. Поищите у ручья в лесу.");
        mode = Infusion;
    }
    else if (id == "golden" || id == "black")
    {
        player.takeDamage();
        notice = "Пар обжёг руки. Трава уцелела. Проверьте рецепт в книге.";
    }
    else if (id == "silver")
    {
        mode = Normal;
        bag.removeItem(Herb);
        bag.addItem(Elixir);
        notice = "По рецепту из книги вы сварили зелье печати.";
    }
    else if (id == "guard")
    {
        mode = Guardian;
        if (ready())
            heardStory = true;
    }
    else if (id == "lineage")
        mode = Past;
    else if (id == "open" && !rune && chapter != Final)
        mode = Echo;
    else if (id == "open" || id == "name" || id == "price")
    {
        if (id == "price")
        {
            player.takeDamage();
            if (!player.isAlive())
                return;
        }
        if (!ready())
            throw std::runtime_error("Печать ещё крепка.");
        const bool returning = chapter == Final;
        places[Secret].unlock();
        chapter = Final;
        moveToLocation(Secret);
        notice = returning       ? "Ключ вновь открыл дверь к алтарю."
                 : id == "name"  ? "Услышав своё имя, Лев выпустил ключ. Дверь открылась."
                 : id == "price" ? "Тень забрала одну жизнь и пропустила вас."
                                 : "Руна на кристалле отогнала тень. Золотой ключ повернулся.";
    }
    else if (id == "hint")
    {
        if (!notes[1])
            notice = "В лесу под камнем у ручья спрятана запись Агаты.";
        else if (!notes[2])
            notice = "Вернитесь в мастерскую и прочитайте дневник Агаты.";
        else
            notice = "Нужен амулет путешественника. Он ждёт вас в магазине.";
    }
    else if (id == "destroy")
        ending = Legacy;
    else if (id == "inherit")
    {
        if (!canInherit())
            throw std::runtime_error("Соберите три записи и принесите амулет. Одна запись спрятана в "
                                     "лесу, другая — в мастерской. Амулет есть у путешественника.");
        ending = Heir;
    }
    else
        throw std::invalid_argument("Неизвестный выбор");
}

void Game::checkEnding()
{
    if (!player.isAlive())
        ending = Defeat;
    if (ending != Playing)
        notice.clear();
}

