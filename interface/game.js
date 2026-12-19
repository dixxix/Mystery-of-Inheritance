"use strict";
const $ = id => document.getElementById(id);
const art = ["shop", "store", "forest", "workshop", "secret"];
const icons = ["heal", "invisible", "letter", "crystal", "key", "herb", "book", "amulet", "seal"];
const chapters = ["I · Наследство","I · Наследство","II · Первая гостья","III · Кристалл","IV · Сделка","V · Тайна Агаты","VI · Алтарь"];
let state, selected = 0, pending = false, timer;
let lastCommand = "";
function send(command) {
  if (pending || cinema.active || paper.active) return;
  lastCommand = command;
  pending = command !== "fullscreen";
  postNative(command);
}
function postNative(command) {
  if (window.chrome?.webview) window.chrome.webview.postMessage(command);
}
function el(tag, text = "", cls = "") {
  const node = document.createElement(tag);
  node.className = cls;
  node.textContent = text;
  return node;
}
function icon(name) {
  const image = el("img");
  image.src = name === "key" || name === "amulet" ? name + ".svg" : "../assets/" + name + ".png";
  image.alt = "";
  image.draggable = false;
  return image;
}
function button(label, fn, cls = "action") {
  const b = el("button", label, cls);
  b.onclick = fn;
  return b;
}
function toast(text) {
  clearTimeout(timer);
  $("toast").textContent = text;
  $("toast").classList.toggle("show", !!text);
  $("objective").hidden = !state || !!state.ending || !!text;
  if (text) timer = setTimeout(() => {
    $("toast").classList.remove("show");
    $("objective").hidden = !state || !!state.ending;
  }, 2800 + text.length * 22);
}
function modal(title, ...children) {
  voice.stop();
  toast("");
  $("modalTitle").textContent = title;
  $("modalContent").replaceChildren(...children);
  if (!$("modal").open) $("modal").showModal();
  $("modalTitle").focus();
  $("modalTitle").parentNode.scrollTop = 0;
}
function closeModal() { $("modal").close(); }
function doCommand(id) {
  if (pending) return;
  closeModal();
  entering = isHome() && (id === "new" || id === "load");
  send(id);
}
function confirmAction(title, desc, yes, id) {
  modal(title, el("p", desc), button(yes, () => doCommand(id)), button("Отмена", closeModal));
}
function journal() {
  const list = state.notes.map((found, index) => {
    const row = button(found ? entries[index].name : ["Распечатать письмо", "Искать в лесу", "Искать в мастерской"][index], () => paper.open(index,{fromJournal:true}), "note");
    row.prepend(icon(found ? "letter" : "lock"));
    row.disabled = !found;
    return row;
  });
  modal(state.ending ? state.speaker : chapters[state.chapter],
    ...(state.ending ? [] : [el("h3","Следующий шаг"),el("p",state.task,"journalTask")]),
    el("h3", state.ending ? "Чем всё закончилось" : "Что происходит"), el("p",state.summary),
    el("h3", "Ваш путь"), el("p", state.history),
    el("h3", "Записи Агаты · " + state.notes.filter(Boolean).length + " из 3"), ...list,
    button("Вернуться", closeModal));
}
function settings() {
  const load = button("Загрузить сохранение", () => confirmAction("Загрузить игру?", "Текущий ход сменится сохранённым.", "Загрузить", "load"));
  load.disabled = !state.saved;
  const save = button("Сохранить игру", () => state.saved ?
    confirmAction("Сохранить игру?", "Это заменит вашу предыдущую ручную запись.", "Сохранить", "save") : doCommand("save"));
  save.disabled = !!state.ending;
  modal("Меню игры", button("Продолжить", closeModal), save, load,
    button("Настройки", options), button("Как играть", guide), button("Главное меню", () => showHome()),
    el("p", "Игра сохраняется автоматически после каждого хода. Ручное сохранение остаётся отдельно.", "sub"));
}
function restart() {
  confirmAction("Начать заново?", "Автосохранение заменится новой историей. Ручное сохранение и открытые концовки останутся.", "Новая игра", "new");
}
function inventory() {
  const slots = $("slots");
  slots.replaceChildren();
  if (!state.items.some(entry => entry[0] === selected)) selected = state.items[0][0];
  for (const [id, name, description, count] of state.items) {
    const b = button("", () => { selected = id; inventory(); }, "slot" + (id === selected ? " selected" : ""));
    b.title = name;
    b.setAttribute("aria-label", name + ", " + count);
    b.append(icon(icons[id]), el("span", count));
    slots.append(b);
    if (id !== selected) continue;
    $("itemName").textContent = name;
    $("itemText").textContent = description;
    $("use").textContent = id === 0 ? "Использовать" : [2,6].includes(id) ? "Прочитать" : "Осмотреть";
    $("use").disabled = !!state.ending && id === 0;
    $("use").onclick = () => {
      if (id === 0) return send("heal");
      if (id === 2) return paper.open(0);
      if (id === 6) return paper.open(3);
      const picture = icon(icons[id]);
      picture.style.cssText = "width:12rem;height:12rem;align-self:center";
      modal(name, picture, el("p", description), button("Вернуться", closeModal));
    };
  }
  for (let i = state.items.length; i < 9; i++) slots.append(el("div", "", "slot"));
}
function choose(id) {
  if (id === "letter") return paper.open(0);
  if (id === "sellShop") return confirmAction("Уехать из города?", "После продажи лавки история завершится. Вы ещё можете остаться и раскрыть тайну Агаты.", "Подписать договор", id);
  if (id === "sellCrystal") return confirmAction("Продать кристалл?", "Агата предупреждала, что незнакомец сможет разрушить печать. Если возьмёте деньги, вернуть кристалл уже не получится.", "Принять 100 монет", id);
  if (id === "destroy") return confirmAction("Разрушить Сердце?", "Агата освободится, но Лев погибнет вместе с тенью. Отменить это решение нельзя.", "Разбить Сердце", id);
  if (id === "inherit") return confirmAction("Стать Хранителем?", "Амулет вернёт Льву сердце. Вы займёте место Агаты и будете охранять двери между мирами.", "Принять наследие", id);
  send(id);
}
function render(next) {
  if ("prefsSaved" in next) {
    if (!next.prefsSaved) toast("Не удалось записать настройки на диск.");
    return;
  }
  const before = state;
  const command = lastCommand;
  lastCommand = "";
  const first = !state;
  pending = false;
  const changed = !state || state.portrait !== next.portrait || state.place !== next.place;
  const note = command !== "load" && !entering && state && next.notes.findIndex((found, i) => i > 0 && found && !state.notes[i]);
  state = next;
  refreshMenu(first);
  $("world").style.backgroundImage = "url(../assets/" + art[state.place] + ".jpg)";
  $("lives").replaceChildren(...[0,1,2].map(n => icon(n < state.hp ? "heart" : "empty")));
  $("lives").title = "Жизни — " + state.hp + " из 3";
  $("coins").textContent = state.coins;
  $("taskCount").textContent = state.ending ? "✓" : Math.max(1,state.chapter) + "/6";
  $("journal").title = state.task;
  $("objective").textContent=state.task;
  $("objective").setAttribute("aria-label",state.task+" Открыть журнал");
  $("locations").replaceChildren(...state.places.map(([name, locked], i) => {
    const b = button(name, () => send("move:" + i), "location" + (state.place === i ? " active" : "") + (locked ? " locked" : ""));
    b.style.setProperty("--bg", "url(../assets/" + art[i] + ".jpg)");
    b.disabled = !!state.ending;
    if (locked) { b.prepend(icon("lock")); b.title = "Как открыть?"; }
    return b;
  }));
  if (changed) {
    const sheet = ["merchant","guardian","stranger"].includes(state.portrait);
    $("actor").className = "";
    void $("actor").offsetHeight;
    $("actor").className = state.portrait + (sheet ? " guest" : "") + " enter";
  }
  const letterVisible = state.portrait === "letter";
  $("actor").classList.toggle("openLetter",letterVisible && state.notes[0]);
  $("actor").onclick = letterVisible ? () => state.notes[0] ? paper.open(0) : choose("unseal") : null;
  $("actor").title = letterVisible ? (state.notes[0] ? "Перечитать записку" : "Распечатать письмо") : "";
  inspectScene(state,command);
  $("phase").textContent = state.ending ? "" : chapters[state.chapter];
  $("speakerName").textContent = state.speaker;
  $("line").textContent = state.line;
  $("line").scrollTop=0;
  const actions = state.actions.map(([id, label]) => button(label, () => choose(id)));
  if (state.ending) {
    actions.push(button("Пересмотреть", () => cinema.ending(state.ending)));
    actions.push(button("Главное меню", () => showHome()));
    if (state.saved) actions.push(button("Загрузить сохранение", () => send("load")));
    actions.push(button("Журнал", journal));
  }
  $("choices").className = actions.length > 4 ? "five" : actions.length === 4 && state.portrait !== "witch" ? "wide" : "";
  $("choices").replaceChildren(...actions);
  inventory();
  if (command==="unseal" && state.notes[0] && !before.notes[0]) {
    paper.open(0,{unseal:true});
    if (state.failed) toast(state.message);
    return;
  }
  if (cinema.onTurn(before, state, command)) return;
  voice.dialogue(command==="load");
  toast(state.message);
  if (!isHome() && note > 0 && state.message === "Новая запись в журнале.") paper.open(note);
}
$("settings").onclick = settings;
$("journal").onclick = journal;
$("objective").onclick = journal;
$("close").onclick = closeModal;
$("modal").onclick = e => { if (e.target === $("modal")) closeModal(); };
document.oncontextmenu = e => e.preventDefault();
document.addEventListener("keydown", e => {
  if ($("curseScreen").open) return;
  if (paper.active) return paper.keys(e);
  if (cinema.active) return cinema.keys(e);
  if ($("modal").open || e.repeat || !state) return;
  if (isHome()) return homeKeys(e);
  if (e.key === "Escape") { e.preventDefault(); settings(); }
  if (e.code === "KeyJ") journal();
  if (e.code === "KeyV" && !e.metaKey && !e.ctrlKey && !$("repeatLine").hidden) $("repeatLine").click();
  if (/^[1-6]$/.test(e.key)) $("choices").children[Number(e.key) - 1]?.click();
});
for (let i = 0; i < 32; ++i) {
  const spark = el("b");
  spark.style.cssText = "left:" + (18 + 64*Math.random()) + "%;top:" + (30 + 46*Math.random()) + "%;animation-delay:-" + 7*Math.random() + "s";
  $("sparks").append(spark);
}
window.chrome?.webview?.addEventListener("message", event => render(event.data));
voice.init();
paper.init();
cinema.init();
initMenu();
send("ready");

