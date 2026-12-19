"use strict";

const prefs = {music:32, effects:60, mute:0, reduced:0, large:0, manual:1, voice:85};
let entering = false, audio, musicBus, effectBus, beat = 0;

function tone(bus, frequency, volume, length, delay=0, type="sine") {
  if (!audio || audio.state !== "running" || document.hidden) return;
  const start = audio.currentTime + delay;
  const osc = audio.createOscillator(), gain = audio.createGain();
  osc.type = type;
  osc.frequency.value = frequency;
  gain.gain.setValueAtTime(0, start);
  gain.gain.linearRampToValueAtTime(volume, start + Math.min(.09, length/6));
  gain.gain.exponentialRampToValueAtTime(.0001, start + length);
  osc.connect(gain).connect(bus);
  osc.start(start);
  osc.stop(start + length + .01);
}
function playMeasure() {
  if (!audio || document.hidden || !prefs.music || prefs.mute) return;
  const chords = [[146.83,220,349.23,440,523.25],[116.54,174.61,293.66,349.23,440],
    [130.81,196,329.63,392,523.25],[110,164.81,261.63,329.63,392]];
  const chord = chords[beat%4];
  tone(musicBus,chord[0],.115,5.4);
  tone(musicBus,chord[1],.065,4.7,.45);
  const pattern = [[2,4,3],[2,3,4],[4,3,2],[3,2,1]][beat%4];
  pattern.forEach((idx,i) => {
    tone(musicBus,chord[idx],.09,3.8,.85+i*.84);
    if (beat%2===0) tone(musicBus,chord[idx]*2,.023,2,.86+i*.84);
  });
  beat++;
}
function mix() {
  if (!audio) return;
  const level = prefs.mute || document.hidden ? 0 : .01;
  const scoreLevel = $("curseScreen").open ? .12 : cinema.active ? .28 : 1;
  musicBus.gain.setTargetAtTime(prefs.music * level * scoreLevel * (voice.playing ? .33 : 1), audio.currentTime, .05);
  effectBus.gain.setTargetAtTime(prefs.effects * level, audio.currentTime, .025);
}
function wakeAudio() {
  if (!audio) {
    const Context = window.AudioContext || window.webkitAudioContext;
    if (!Context) return;
    try {
      audio = new Context();
      musicBus = audio.createGain();
      effectBus = audio.createGain();
      musicBus.connect(audio.destination);
      effectBus.connect(audio.destination);
      mix();
      setInterval(playMeasure,4200);
    } catch { return; }
  }
  if (audio.state === "suspended") audio.resume().then(() => { if (!beat) playMeasure(); }).catch(()=>{});
  else if (!beat) playMeasure();
}
function applyPrefs(save=false) {
  document.body.classList.toggle("reduced", !!prefs.reduced);
  document.body.classList.toggle("large", !!prefs.large);
  $("sound").classList.toggle("muted", !!prefs.mute);
  $("sound").title = prefs.mute ? "Включить звук" : "Выключить звук";
  $("sound").setAttribute("aria-label", $("sound").title);
  voice.sync();
  if (save) postNative("prefs:" + Object.values(prefs).join(" "));
}
function options() {
  const controls = [];
  for (const [key,label] of Object.entries({music:"Музыка",effects:"Звуки игры",voice:"Голоса",mute:"Выключить звук",reduced:"Без анимации",large:"Крупный текст диалогов",manual:"Листать кат-сцены вручную"})) {
    const row = el("label",label,"optionRow");
    const input = el("input");
    input.id = "pref-" + key;
    row.append(input);
    if (key === "music" || key === "effects" || key === "voice") {
      input.type="range";
      input.value=prefs[key];
      input.style.setProperty("--volume",input.value+"%");
      const value = el("output",input.value + " %");
      row.append(value);
      input.oninput = () => {
        prefs[key] = Number(input.value);
        value.textContent=input.value + " %";
        input.style.setProperty("--volume",input.value+"%");
        voice.sync();
      };
      input.onchange = () => {
        applyPrefs(true);
        if (key === "effects") tone(effectBus,659,.16,.32);
        else if (key === "voice") voice.play("Войти велел ровно в полночь.","sample");
        else tone(musicBus,392,.16,.7);
      };
    } else {
      input.type="checkbox";
      input.checked=!!prefs[key];
      input.onchange = () => { prefs[key] = Number(input.checked); applyPrefs(true); };
    }
    controls.push(row);
  }
  modal("Настройки",...controls,button("На весь экран / В окно",()=>postNative("fullscreen")),
    button("Готово",isHome() ? closeModal : settings));
}
function guide() {
  modal("Как играть",
    el("h3","Ваша лавка"),
    el("p","Нажмите на конверт и прочтите письмо. Лист можно отложить клавишей Esc. После письма осмотрите лавку. Нажимайте на предметы в центре или выбирайте действия внизу мышью и цифрами 1–6. Кадры кат-сцен листайте стрелкой → или щелчком по рисунку."),
    el("h3","Карта и предметы"),
    el("p","Слева выберите место. Замок подскажет, как туда попасть. Справа нажмите на предмет, чтобы прочитать описание или использовать его."),
    el("h3","Задания и сохранения"),
    el("p","V повторяет или останавливает реплику. Нажмите на цель под счётчиком жизней или на клавишу J. В журнале есть краткий пересказ событий и записи Агаты. Кольца книги можно поворачивать по отдельности. В меню Esc можно сохранить игру перед важным выбором. Каждый ход также сохраняется автоматически."),
    button("Посмотреть пролог",()=>{closeModal();cinema.intro(guide);}),
    button("Об игре",about),button("Назад",isHome() ? closeModal : settings));
}
function about() {
  modal("Тайна старого наследства",
    el("p","Вы унаследовали лавку Агаты. В полночь пришло письмо с просьбой о помощи. Найдите путь в мастерскую под лавкой и узнайте, почему остановились часы."),
    el("h3","Группа ИС-33"),
    el("p","М. Р. Сергеева, А. В. Черногорова, Я. А. Магденко, К. П. Гогина, А. Г. Ярошенко"),
    el("p","Русская озвучка · синтез речи Silero TTS v5.6","sub"),
    el("p","Шрифты Cormorant Garamond и Marck Script · SIL OFL 1.1","sub"),button("Назад",guide));
}
function collection() {
  const titles = ["Наследие мага","Проклятый магазин","Новая жизнь","Истинный наследник"];
  const rows = titles.map((title,i) => {
    const found = state.unlocked & (1<<i);
    const row = found ? button(title,()=>{closeModal();cinema.ending(i+1,collection);},"note replay")
                      : el("div","Неизвестная концовка","note");
    row.prepend(icon(found ? ["crystal","seal","letter","amulet"][i] : "lock"));
    return row;
  });
  modal("Концовки",el("p","Открыто " + $("completion").textContent,"sub"),...rows,
    el("p",state.unlocked ? "Нажмите на открытую концовку, чтобы пересмотреть её." : "Сохранитесь перед важным решением, чтобы потом выбрать другой путь.","sub"),button("Назад",closeModal));
}
function isHome() {return document.body.classList.contains("home");}
function showHome(home=true) {
  voice.stop();
  closeModal();
  toast("");
  document.activeElement?.blur();
  document.body.classList.toggle("home",home);
  $("playfield").toggleAttribute("inert",home);
  $("titleScreen").toggleAttribute("inert",!home);
  if (!home) {
    tone(effectBus,523,.1,1);
    tone(effectBus,784,.075,1.3,.16);
  }
}
function refreshMenu(first) {
  if (first) {
    const values=state.preferences.split(" ").map(Number);
    Object.keys(prefs).forEach((key,i)=>prefs[key]=values[i]);
    applyPrefs();
  }
  $("begin").disabled=false;
  $("begin").firstChild.textContent=state.progress ? "Продолжить" : "Начать игру";
  $("begin").title=state.progress ? "Глава «"+chapters[state.chapter]+"»" : "Войти в лавку Агаты";
  $("fresh").hidden=!state.progress;
  $("loadGame").hidden=!state.saved;
  $("opening").classList.toggle("compact",state.progress || state.saved);
  $("completion").textContent=[1,2,4,8].filter(n => state.unlocked & n).length+" / 4";
  if (entering) {
    entering=false;
    if (!state.failed) showHome(false);
  }
}
function homeKeys(e) {
  if (!state || e.altKey || e.ctrlKey || e.metaKey) return;
  const buttons=[...$("startActions").querySelectorAll("button:not([hidden])")];
  const i=buttons.indexOf(document.activeElement);
  if (e.key==="ArrowUp" || e.key==="ArrowDown") {
    e.preventDefault();
    const down=e.key==="ArrowDown";
    buttons[i<0 ? (down ? 0 : buttons.length-1) : (i+buttons.length+(down?1:-1))%buttons.length].focus();
  } else if (e.key==="Enter" && !document.activeElement.matches("button")) {
    e.preventDefault(); $("begin").click();
  }
}
function initMenu() {
  for (const b of $("startActions").children) b.append(el("i"),el("i"));
  $("begin").onclick=()=>{
    if (state.ending) return doCommand("new");
    showHome(false);
    if (!state.progress) cinema.intro();
    else voice.dialogue(true);
  };
  $("fresh").onclick=restart;
  $("loadGame").onclick=()=>state.progress ?
    confirmAction("Загрузить сохранение?","Автосохранение заменится ручной записью.","Загрузить","load") : doCommand("load");
  $("options").onclick=options;
  $("guide").onclick=guide;
  $("leave").onclick=()=>modal("Выйти из игры?",el("p","Закрыть лавку до следующего визита?"),
    button("Выйти",()=>postNative("quit")),button("Остаться",closeModal));
  $("expand").onclick=()=>postNative("fullscreen");
  $("sound").onclick=()=>{prefs.mute=1-prefs.mute;applyPrefs(true);};
  $("collection").onclick=collection;
  let pats=0;
  $("cat").onclick=()=>{
    toast(["Кот прищурился и тихонько замурлыкал.","На ошейнике выгравировано имя — Агата.","Кот смотрит на луну. Кажется, это подсказка."][pats++%3]);
    tone(effectBus,294,.1,.24);tone(effectBus,392,.08,.42,.12);
  };
  for (let i=0;i<42;i++) {
    const mote=el("b");
    mote.style.cssText="left:"+(3+Math.random()*94)+"%;top:"+(13+Math.random()*85)+"%;animation-delay:-"+Math.random()*8+"s";
    $("lights").append(mote);
  }
  document.addEventListener("pointerdown",wakeAudio);
  document.addEventListener("keydown",wakeAudio);
  document.addEventListener("visibilitychange",mix);
  document.addEventListener("click",e=>{
    if (e.target.closest("button:not(:disabled)")) tone(effectBus,660,.075,.22);
  },true);
}
