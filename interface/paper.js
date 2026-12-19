"use strict";

const entries = [
  {
    name:"Записка на прилавке", heading:"Моему наследнику",
    lines:["Если часы снова бьют полночь, печать под лавкой слабеет. Я держу её из последних сил. Помоги мне.",
      "Открой лавку. Волшебник вернёт тебе мой кристалл. Не отдавай его человеку в чёрном плаще. Кристалл в его руках разрушит печать.",
      "Кристалл откроет склад. Книга укажет путь ко мне, а в сундуке спрятан ключ. Вспомни, что растёт и убывает в ночном небе."],
    signed:"Агата"
  },
  {
    name:"Запись под камнем", heading:"У старой переправы",
    lines:["Страж переправы хотел мне помочь. Он коснулся Сердца голой рукой и превратился в зверя. Не повторяй его ошибки.",
      "Я доверила свой амулет путешественнику. Ищи его в лавке.",
      "Береги амулет до алтаря. Если потратишь его на защиту, попроси у путника другой."],
    signed:"Агата"
  },
  {
    name:"Дневник из мастерской", heading:"Из моего дневника",
    lines:["Мой брат Лев хотел, чтобы я никогда не старела. Он остановил время. Его тень ожила и едва не поглотила город.",
      "Я запечатала сердце Льва под лавкой. Тень лишилась силы, но всё ещё ищет кристалл. Если преградит путь, назови брата по имени.",
      "Чтобы вернуть Льву сердце, займи моё место у алтаря. Для этого нужны амулет и три записи — письмо, записка у переправы и этот дневник."],
    signed:"Агата"
  },
  {
    name:"Рецепт", heading:"Зелье печати",
    lines:["Собери пучок лунной травы. Береги капли росы на листьях.",
      "В мастерской опусти траву в котёл и дождись, пока над ним не появится серебряная нить пара.",
      "Сними зелье с огня. Оно проявит замок на тайной двери, а у алтаря смоет пепел."],
    signed:"Агата"
  }
];

const paper = (() => {
  let returnToJournal=false, previousFocus, printed=false, pendingTimers=[];
  const desk=()=> $("readingDesk");
  const active=()=> !desk().hidden;
  function fit() {
    if (!active()) return;
    const block=$("handwriting");
    block.style.fontSize="1em";
    // Шрифт и переносы строк могут отличаться в WebKit и WebView2.
    for(let i=1;i<=26 && block.scrollHeight>block.clientHeight+1;i++) {
      block.style.fontSize=(1-i*.012)+"em";
    }
  }
  function typeface() {
    desk().classList.toggle("printed",printed);
    $("printType").setAttribute("aria-pressed",String(printed));
    $("printType").textContent=printed?"Почерк Агаты":"Печатный шрифт";
    fit();
  }
  function rustle(length,pitch) {
    if (!audio || audio.state!=="running" || prefs.mute) return;
    const count=Math.floor(length*audio.sampleRate);
    const noise=audio.createBuffer(1,count,audio.sampleRate);
    const data=noise.getChannelData(0);
    for(let i=0;i<count;i++) {
      const t=i/count;
      data[i]=(2*Math.random()-1)*Math.pow(Math.sin(Math.PI*t),2)*(.16+.09*Math.sin(33*t)+.06*Math.sin(81*t));
    }
    const source=audio.createBufferSource(),filter=audio.createBiquadFilter();
    source.buffer=noise;
    filter.type="bandpass";
    filter.frequency.value=pitch;
    source.connect(filter).connect(effectBus);
    source.start();
  }
  function reveal(read=true) {
    pendingTimers.forEach(clearTimeout);
    pendingTimers=[];
    desk().classList.remove("unsealing");
    if(read) voice.paperVoice([...$("paragraphs").children].map(p=>p.textContent).join(" "));
  }
  function open(i,{fromJournal=false,unseal=false}={}) {
    if (active() || cinema.active || !entries[i]) return;
    voice.stop();
    returnToJournal=fromJournal;
    if ($("modal").open) closeModal();
    previousFocus=document.activeElement;
    toast("");
    $("playfield").setAttribute("inert","");
    const note=entries[i];
    $("salutation").textContent=note.heading;
    $("paragraphs").replaceChildren(...note.lines.map(text=>el("p",text)));
    $("signedBy").textContent=note.signed;
    $("foldLetter").textContent=fromJournal?"К журналу":i===3?"Закрыть книгу":i===0?"Отложить письмо":"Отложить лист";
    desk().hidden=false;
    const animate=unseal && !prefs.reduced && !matchMedia("(prefers-reduced-motion: reduce)").matches;
    desk().classList.toggle("unsealing",animate);
    desk().focus({preventScroll:true});
    typeface();
    document.fonts.ready.then(fit);
    if(animate) {
      pendingTimers=[
        setTimeout(()=>rustle(.13,3400),400),
        setTimeout(()=>rustle(.46,1200),650),
        setTimeout(()=>rustle(.54,1750),1110),
        setTimeout(()=>rustle(.71,2300),1650),
        setTimeout(reveal,2460)
      ];
    } else {rustle(.28,1700);reveal();}
  }
  function close() {
    if (!active()) return;
    reveal(false);
    voice.stop();
    desk().hidden=true;
    $("playfield").removeAttribute("inert");
    rustle(.29,1250);
    // Сначала закончим обработку Escape, иначе WebKit закроет и журнал.
    if(returnToJournal) setTimeout(journal,0);
    else if(previousFocus?.isConnected) previousFocus.focus({preventScroll:true});
  }
  function keys(e) {
    if(e.ctrlKey || e.metaKey || e.altKey) return;
    if(e.key==="Tab") {
      e.preventDefault();
      if (desk().classList.contains("unsealing")) reveal();
      const buttons=[...$("paperTools").querySelectorAll("button:not([hidden])")];
      const i=buttons.indexOf(document.activeElement);
      buttons[i<0 ? (e.shiftKey ? buttons.length-1 : 0) : (i+(e.shiftKey?-1:1)+buttons.length)%buttons.length].focus();
      return;
    }
    if (e.key==="Escape") {e.preventDefault();if(!e.repeat) close();}
    else if((e.key==="Enter" || e.code==="Space") && !document.activeElement.matches("button")){
      e.preventDefault();
      if(!e.repeat) desk().classList.contains("unsealing") ? reveal() : close();
    }
  }
  function init() {
    $("printType").onclick=()=>{printed=!printed;typeface();};
    $("foldLetter").onclick=close;
    desk().onclick=()=>{if(desk().classList.contains("unsealing")) reveal();};
    window.addEventListener("resize",fit);
    document.fonts.load('24px Marck',"Агата").then(fit);
  }
  return {open,init,keys,get active(){return active();}};
})();
