"use strict";

// Предметы и кнопки под диалогом отправляют одни и те же команды в игру.
function inspectScene(scene,command) {
  const box=$("inspection"),kind=scene.portrait;
  const focused=box.contains(document.activeElement);
  box.replaceChildren();
  box.className=kind;
  box.hidden=false;
  function pick(id,asset,caption) {
    const b=button("",()=>choose(id),"sample");
    b.dataset.action=id;
    b.append(icon(asset),el("span",caption));
    box.append(b);
    return b;
  }
  if(kind==="bottles") {
    pick("violet","heal","Лиловый");
    pick("blue","invisible","Синий");
  } else if (kind==="flowers") {
    pick("firstLeaf","herb","Роса сверху");
    pick("dewleaf","herb","Роса снизу");
    pick("dryLeaf","herb","Без росы");
  } else if (kind==="clasp") {
    box.append(el("div","","binding"));
    const names=["Солнце","Месяц","Звезда"];
    [...scene.puzzle].forEach((value,i)=>{
      const b=button("",()=>choose("ring"+i),"dial");
      b.dataset.action="ring"+i;
      b.setAttribute("aria-label",["Левое","Среднее","Правое"][i]+" кольцо. "+names[value]+". Повернуть");
      b.append(el("b",["☀","☾","✦"][value]),el("span",names[value]));
      if (command==="ring"+i) b.classList.add("turn");
      box.append(b);
    });
  } else if(kind==="ritual") {
    const pieces=[["washSlot","seal","Зелье печати"],["lightSlot","crystal","Кристалл"],["keySlot","key","Ключ"]];
    for(const i of [2,1,0]) {
      const b=pick(...pieces[i]);
      b.disabled=i<Number(scene.puzzle);
      if (b.disabled) b.lastChild.textContent="✓ "+pieces[i][2];
    }
  } else box.hidden=true;
  if (focused && !box.hidden) {
    (box.querySelector('[data-action="'+command+'"]:enabled') || box.querySelector("button:enabled"))?.focus({preventScroll:true});
  }
}
