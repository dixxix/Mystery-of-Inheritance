"use strict";

// Каждая сцена состоит из кадров. Время задано в секундах, мысли выделены курсивом.
const cinema = (() => {
  const shot = (image, text, fx, seconds=5, thought=false) => ({image,text,fx,seconds,thought});
  const thought = (image,text,fx,seconds=5) => shot(image,text,fx,seconds,true);
  const prologue = [
    shot("notary","Моя родственница Агата завещала мне лавку. Нотариус вручил мне ключ.","wax",3.3),
    shot("night","Войти велел ровно в полночь.","rain",3.1),
    thought("cat","Откуда ты знаешь дорогу? Я ведь и сам здесь впервые.","rain",4.6),
    shot("shop","Под прилавком часы отбили двенадцать. Потом ещё раз. И ещё.","midnight",5),
    thought("letter","Письмо от Агаты? На конверте свежий воск. Она что, только что была здесь?","wax",5.8)
  ];
  const finales = [
    null,
    ["Наследие мага", [
      shot("secret","Сердце треснуло. Крошечные осколки повисли в воздухе, и в каждом я увидел Льва.","burst",5.8),
      shot("cloak","Когда они упали, Агата стояла одна. Она долго разглаживала пустой рукав его плаща.","sun",6.2),
      thought("shop","Час ночи. Наконец-то. Почему же мне так хочется вернуть эту минуту?","hour",5.2)
    ]],
    ["Проклятый магазин", [
      shot("shop","Я взял сто монет. Незнакомец сжал кристалл, и в подвале с треском лопнула печать.","omen",6.3),
      shot("curse","Тень хлынула на улицы. Люди открывали двери своих домов и попадали в мою лавку.","shadow",5.8),
      thought("door","Надо выпустить их. Где же ручка? Я же только что… с этой стороны была ручка.","fade",5.6)
    ]],
    ["Новая жизнь", [
      shot("letter","Я подписал договор и положил ключ на конверт. Впервые за ночь часы замолчали.","wax",5.7),
      shot("train","Утренний поезд шёл вдоль моря. На каждой станции я ждал, что в купе войдёт кот.","sea",5.7),
      thought("cat","Через год пришла открытка. Всего два слова. «Кот прижился».","sun",4.9)
    ]],
    ["Истинный наследник", [
      shot("secret","Я прочёл по строке из каждой записи. Амулет вспыхнул, и сердце вернулось в грудь Льва.","burst",6),
      shot("reunion","«Прости, что так долго», — прошептал Лев. Сестра обняла его, не дав договорить.","sun",6.2),
      thought("night","Теперь я храню двери между мирами. А Агата и Лев впервые за триста лет встретили рассвет вместе.","dawn",5.9)
    ]],
    ["Последняя искра", [
      shot("shop","Звон в ушах стих. Ещё миг я слышал, как под прилавком бьётся чужое сердце.","midnight",5.5),
      thought("cat","Не жди меня. Беги к двери. Вдруг в этот раз ты успеешь их предупредить?","fade",5.2),
      shot("letter","Нотариус обмакнул перо в чернила и вывел на конверте другую фамилию.","fade",5.4)
    ]]
  ];
  const pair = {notary:["trail","top"],paws:["trail","bottom"],cat:["threshold","top"],door:["threshold","top"],letter:["threshold","bottom"],
    cloak:["bonds","top"],reunion:["bonds","bottom"],curse:["fates","top"],train:["fates","bottom"]};

  function arrival(next) {
    const canFollowCat=next.actions.some(([id])=>id==="cat");
    const hasHerb=next.items.some(([id])=>id===5);
    // Отдельный крупный план перед общим видом новой локации.
    switch (next.place) {
      case 0: return [
        shot("night","Я потянул дверь на себя. Стекло тихо звякнуло.","rain",3.1),
        thought("shop",next.chapter===3 && hasHerb ? "В кармане пахнет лунной травой. А в лавке всё та же полночь." : "Моё отражение вошло на секунду раньше меня.","wax",4.2)
      ];
      case 1: return [
        shot("lantern","За дверью склада дрожал огонёк.","dust",2.7),
        thought("store","Вот и сундук из письма. А рядом книга с гербом нашей семьи.","dust",3.8)
      ];
      case 2: return [
        canFollowCat ? thought("paws","На мокрой тропе следы лап. Так вот куда спешил кот ведьмы…","forest",4.2)
                     : shot("night","Последний фонарь погас у меня за спиной.","rain",3.1),
        shot("forest","За ручьём что-то звякнуло. Словно кто-то тащит по камням цепь.","forest",4.2)
      ];
      case 3: return [
        shot("grimoire","На последней странице я нашёл план лестницы. Она вела под лавку, к мастерской Агаты.","wax",3.6),
        thought("workshop","Пахнет лавандой. Как в письме. Агата, ты здесь?","embers",3.3)
      ];
      case 4: return [
        shot("portal","За дверью билось сердце Льва. Вот что Агата охраняла все эти годы.","omen",3.3),
        thought("secret","На алтаре три углубления. Прежде чем решать судьбу Льва, надо снять печать.","pulse",4.1)
      ];
      default: return [shot(art[next.place],next.places[next.place][0],"dust",2.5)];
    }
  }

  let sequence=null, index=0, elapsed=0, frameId=0, lastTime=0, paused=false, reduced=false;
  let callback, picture, current, canvas, ctx, focusBefore, sounds=[], prevPaint=-1;
  const dots=Array.from({length:200},(_,i)=>({
    x:((i*73+19)%211)/211, y:((i*43+17)%199)/199, z:((i*67+11)%193)/193
  }));
  const details = {
    lantern:{scene:"store",focus:"31% 94%",zoom:2.4},
    portal:{scene:"workshop",focus:"98% 43%",zoom:2.3},
    grimoire:{scene:"film-desk",focus:"50% 50%",zoom:1.04}
  };
  function sourceFor(image) {
    if (details[image]) image=details[image].scene;
    return "../assets/"+(pair[image] ? "film-"+pair[image][0]+".png" :
                          image+(image==="night" || image==="film-desk"?".png":".jpg"));
  }
  function imageFor(frame) {
    const node=el("div","","filmImage "+frame.fx);
    const entry=pair[frame.image];
    if (entry) node.classList.add("pair",entry[1]);
    node.style.backgroundImage="url("+sourceFor(frame.image)+")";
    const focus={cat:"32% 38%",letter:"56% 55%",door:"80% 34%",cloak:"55% 60%",reunion:"58% 36%",train:"50% 40%",night:"74% 58%",forest:"56% 66%",secret:"50% 46%"};
    if (frame.image==="grimoire") node.classList.add("grimoire");
    node.style.transformOrigin=details[frame.image]?.focus || focus[frame.image] || "50% 50%";
    return node;
  }
  function start(title, frames, after) {
    if (sequence) return;
    focusBefore=document.activeElement;
    sequence=frames;
    callback=after;
    reduced=!!prefs.reduced || matchMedia("(prefers-reduced-motion: reduce)").matches;
    toast("");
    $("filmTitle").textContent=title;
    $("playfield").setAttribute("inert","");
    $("titleScreen").setAttribute("inert","");
    document.body.classList.add("watching");
    $("cinema").hidden=false;
    $("cinema").focus();
    $("filmProgress").replaceChildren(...frames.map(()=>{
      const track=el("i");track.append(el("b"));return track;
    }));
    mix();
    paused=false;
    for (const f of frames) {
      const preload=new Image();
      preload.src=sourceFor(f.image);
    }
    jump(0);
  }
  function stopSounds() {
    for(const node of sounds) node.stop();
    sounds=[];
  }
  function finish() {
    if (!sequence) return;
    cancelAnimationFrame(frameId);
    stopSounds();
    voice.stop();
    sequence=null;
    document.body.classList.remove("watching");
    $("cinema").hidden=true;
    $("filmShots").replaceChildren();
    $(isHome()?"titleScreen":"playfield").removeAttribute("inert");
    mix();
    if (focusBefore?.isConnected && !focusBefore.closest("[inert]")) focusBefore.focus({preventScroll:true});
    const after=callback;
    callback=null;
    after?.();
  }
  function jump(next) {
    if (!sequence) return;
    if (next>=sequence.length) return finish();
    if (next<0) return;
    cancelAnimationFrame(frameId);
    stopSounds();
    if (current && elapsed>=current.seconds) paused=false;
    index=next;current={...sequence[index]};elapsed=0;prevPaint=-1;
    const spoken=voice.play(current.text,"film",paused);
    current.seconds=Math.max(current.seconds,spoken+.38);
    const shots=$("filmShots");
    if (shots.children.length>=2) shots.firstChild.remove();
    const layer=el("div","","filmShot");
    picture=imageFor(current);
    if (paused) layer.style.animation="none";
    layer.append(picture);
    shots.append(layer);
    $("filmText").textContent=current.text;
    $("filmText").classList.toggle("thought",current.thought);
    $("filmPrev").disabled=!index;
    $("filmNext").firstChild.textContent=index===sequence.length-1 ? "Завершить" : "Далее";
    $("filmNext").title=index===sequence.length-1 ? "Завершить сцену (→)" : "Следующий кадр (→)";
    $("filmStage").title=$("filmNext").title;
    lastTime=performance.now();
    updatePause();
    draw();
    if (!paused) frameId=requestAnimationFrame(tick);
  }
  function updatePause() {
    const waiting=paused && elapsed>=current.seconds;
    $("filmNext").classList.toggle("awaiting",waiting);
    $("filmPause").title=waiting ? "Следующий кадр (пробел)" : paused ? "Продолжить (пробел)" : "Пауза (пробел)";
    $("filmPause").setAttribute("aria-label",waiting?"Следующий кадр":paused?"Продолжить":"Пауза");
    $("filmPause").querySelector("path").setAttribute("d",paused?"M7 5L18 12L7 19Z":"M8 5V19M16 5V19");
  }
  function pause() {
    if (!sequence) return;
    if (paused && elapsed>=current.seconds) {
      paused=false;
      return jump(index+1);
    }
    paused=!paused;
    updatePause();
    if (paused) {
      voice.pause();
      cancelAnimationFrame(frameId);
      stopSounds();
      $("filmShots").lastChild.style.animation="none";
    } else {
      voice.resume();
      lastTime=performance.now();
      frameId=requestAnimationFrame(tick);
    }
  }
  function tick(now) {
    if (!sequence || paused) return;
    elapsed+=Math.max(0,Math.min(100,now-lastTime))*.001;
    lastTime=now;
    if(elapsed>=current.seconds) {
      if (voice.playing && elapsed<current.seconds+3) {
        frameId=requestAnimationFrame(tick);
        return;
      }
      if (!prefs.manual) return jump(index+1);
      elapsed=current.seconds;
      draw();
      pause();
      return;
    }
    draw();
    frameId=requestAnimationFrame(tick);
  }
  function draw() {
    const p=elapsed/current.seconds;
    [...$("filmProgress").children].forEach((track,i)=>{
      track.firstChild.style.transform="scaleX("+(i<index?1:i===index?p:0)+")";
    });
    if (prevPaint>=0 && elapsed-prevPaint<1/32) return;
    if (!paused) cue(current.fx,prevPaint,elapsed);
    prevPaint=elapsed;
    const t=reduced ? 0 : elapsed;
    const progress=reduced ? .5 : p;
    const zoom=details[current.image] ? details[current.image].zoom+progress*.08 :
      current.image==="door"?1.73+progress*.28:current.image==="night"?1.2+progress*.13:
      current.image==="train" || current.image==="reunion"?1.14-progress*.12:1.01+progress*.09;
    picture.style.transform="translate(-50%,-50%) scale("+zoom+")";
    const scale=Math.min(1.5,devicePixelRatio);
    const w=Math.round(canvas.clientWidth*scale), h=Math.round(canvas.clientHeight*scale);
    if(w!==canvas.width || h!==canvas.height){canvas.width=w;canvas.height=h;}
    else if(reduced && elapsed>0) return;
    ctx.clearRect(0,0,w,h);
    paint(current.fx,t,w,h,progress);
  }
  function keys(e) {
    if(e.altKey || e.ctrlKey || e.metaKey) return;
    if(e.repeat){e.preventDefault();return;}
    if(e.key==="Tab") {
      const buttons=[...$("cinema").querySelectorAll("button:not(:disabled)")];
      const i=buttons.indexOf(document.activeElement);
      buttons[(i+(e.shiftKey?-1:1)+buttons.length)%buttons.length].focus();
    } else if (e.key==="Escape") finish();
    else if (e.code==="Space") pause();
    else if (e.key==="ArrowLeft") jump(index-1);
    else if (e.key==="ArrowRight" || (e.key==="Enter" && !document.activeElement.matches("button"))) jump(index+1);
    else return;
    e.preventDefault();
  }
  function intro(after){start("Пролог  ·  Двенадцатый удар",prologue,after);}
  function showCurse(after) {
    const screen=$("curseScreen");
    const action=(label,fn,cls="entry")=>button(label,()=>{
      screen.close();
      fn();
    },cls);
    const actions=[];
    const links=[action("Пересмотреть финал",()=>ending(2,after),"replayEnding")];
    if(isHome()) {
      actions.push(action("К концовкам",after || collection,"entry primary"));
    } else {
      if(state.saved) actions.push(action("Загрузить сохранение",()=>doCommand("load"),"entry primary"));
      actions.push(action("Начать заново",()=>doCommand("new"),state.saved?"entry":"entry primary"),
                   action("Главное меню",()=>showHome()));
      links.push(action("Журнал",journal,"endingJournal"));
    }
    $("curseActions").replaceChildren(...actions);
    $("curseLinks").replaceChildren(...links);
    screen.oncancel=e=>{
      e.preventDefault();
      screen.close();
      if(after) after();
    };
    screen.showModal();
    $("curseTitle").focus();
    mix();
    tone(effectBus,82.41,.2,3.8);
    tone(effectBus,164.81,.1,2.7,.05);
    tone(effectBus,246.94,.075,2.1,.22);
  }
  function ending(number,after){
    const [title,frames]=finales[number];
    start((number===5?"Поражение":"Эпилог")+"  ·  "+title,frames,number===2?()=>showCurse(after):after);
  }
  function onTurn(before,next,command) {
    if (!before || next.failed || isHome() || ["save","load","ready"].includes(command)) return false;
    if (command==="new") { intro(); return true; }
    if (!before.ending && next.ending) {ending(next.ending);return true;}
    const notify=()=>{toast(next.message);voice.dialogue(true);};
    if (before.place!==next.place) {
      if (!(before.visited & (1<<next.place))) {
        start(next.places[next.place][0],arrival(next),notify);
        return true;
      }
      if (!prefs.reduced && !matchMedia("(prefers-reduced-motion: reduce)").matches)
        $("playfield").animate([{opacity:.16},{opacity:1}],{duration:420,easing:"ease-out"});
    } else if (command==="admit") {
      start("У порога",[thought("night",before.rune?
        "Руна на кристалле вспыхнула ещё до стука. Волшебник знал, кто придёт.":
        "Колокольчик молчит. Тогда почему под дверью лежит чья-то тень?","omen",4.7)],notify);
      return true;
    }
    return false;
  }
  function init() {
    $("curseScreen").addEventListener("close",mix);
    $("curseScreen").addEventListener("keydown",e=>{
      if(!["ArrowLeft","ArrowRight","ArrowDown","ArrowUp"].includes(e.key)) return;
      e.preventDefault();
      const buttons=[...$("curseScreen").querySelectorAll("button")];
      const i=buttons.indexOf(document.activeElement);
      const step=e.key==="ArrowLeft" || e.key==="ArrowUp" ? -1 : 1;
      buttons[i<0 ? (step>0?0:buttons.length-1) : (i+step+buttons.length)%buttons.length].focus();
    });
    canvas=$("filmFx");ctx=canvas.getContext("2d");
    $("filmSkip").onclick=finish;
    $("filmNext").onclick=$("filmStage").onclick=()=>jump(index+1);
    $("filmPrev").onclick=()=>jump(index-1);
    $("filmPause").onclick=pause;
    let suspended=false;
    document.addEventListener("visibilitychange",()=>{
      if (document.hidden) {
        suspended=!!sequence && !paused;
        if (suspended) pause();
      } else {
        if (suspended && sequence && paused) pause();
        suspended=false;
      }
    });
    window.addEventListener("resize",()=>{if(sequence && paused) draw();});
  }
  // Ноты привязаны к ходу сцены. При переходе между кадрами хвосты звуков гаснут.
  function cue(fx,from,to) {
    if (!audio || audio.state!=="running" || document.hidden || prefs.mute) return;
    function play(at,hz,duration,level=.12,sweep=1) {
      if(from>=at || at>to) return;
      const start=audio.currentTime, node=audio.createOscillator(), gain=audio.createGain();
      node.frequency.setValueAtTime(hz,start);
      node.frequency.exponentialRampToValueAtTime(hz*sweep,start+duration);
      gain.gain.setValueAtTime(.0001,start);
      gain.gain.exponentialRampToValueAtTime(level,start+Math.min(.035,duration/5));
      gain.gain.exponentialRampToValueAtTime(.0001,start+duration);
      node.connect(gain).connect(effectBus);
      node.start();node.stop(start+duration);
      sounds.push(node);
    }
    function bell(at,root) {
      [1,2.01,2.98,4.14].forEach((ratio,i)=>play(at,root*ratio,3.8-i*.66,.17/(i+1)));
    }
    if (fx==="midnight" || fx==="hour") {
      for(let n=0;n<6;n++) play(n+.17,n%2?760:940,.065,.09,.38);
      if (fx==="midnight"){bell(.38,146.83);bell(2.38,146.83);bell(4.38,146.83);}
      else bell(2.7,220);
    } else if(fx==="pulse" || fx==="shadow" || fx==="omen") {
      for(let n=0;n<5;n++) {
        play(.3+n*1.14,106,.39,.29,.45);play(.53+n*1.14,88,.31,.16,.51);
      }
    } else if(fx==="rain") {
      for(let i=0;i<32;i++) play(.13+i*.156,560+dots[i].z*530,.17,.028,1.53);
      if(current.image==="cat") bell(.6,523.25);
    } else if(fx==="forest") {
      [0,1,2,3,4].forEach(i=>play(.5+i*.185,1318+350*dots[i].x,.35,.042,i%2?1.18:.82));
      bell(3.1,659);
    } else if(fx==="sea") {
      [392,493.88].forEach(n=>play(.4,n,2.9,.09,.94));
      for(let i=0;i<16;i++) play(i*.31,100,.18,.07,.45);
    } else if(fx==="fade") play(.1,174,4.6,.18,.51);
    else if(fx==="burst" || fx==="sun" || fx==="dawn") {
      [293.66,440,587.33,739.99,880].forEach((n,i)=>play(.2+i*.29,n,3,.105));
    } else {play(.25,329.63,1.9);play(.67,493.88,2.1,.07);}
  }
  function glow(x,y,r,color,level) {
    const grad=ctx.createRadialGradient(x,y,0,x,y,r);
    grad.addColorStop(0,color);grad.addColorStop(1,"transparent");
    ctx.save();ctx.globalCompositeOperation="lighter";ctx.globalAlpha=level;
    ctx.fillStyle=grad;ctx.fillRect(x-r,y-r,2*r,2*r);ctx.restore();
  }
  function paint(fx,t,w,h,p) {
    const unit=h/580, tau=Math.PI*2;
    ctx.save();
    if(fx==="rain"){
      ctx.lineWidth=Math.max(.65,unit*.85);
      for(const d of dots) {
        const y=((d.y+t*(.74+d.z*.92))%1)*h;
        const x=((d.x+1-y*.26/w)%1)*w;
        const len=(6+21*d.z)*unit;
        ctx.strokeStyle="rgba(182,207,255,"+(.08+d.z*.29)+")";
        ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(x-len*.26,y+len);ctx.stroke();
        if (d.z<.17) {
          const a=(d.y+t*1.63)%1;
          ctx.beginPath();ctx.ellipse(d.x*w,(.8+d.z)*h,23*a*unit,4*a*unit,0,0,tau);
          ctx.strokeStyle="rgba(255,230,193,"+(.35*(1-a))+")";ctx.stroke();
        }
      }
      glow(.69*w,.54*h,.32*h,"#fc9e39",.12+.03*Math.sin(t*5));
    } else {
      const cold=["forest","shadow","pulse","burst","omen","fade"].includes(fx);
      const color=fx==="forest"?"#87ffee":cold?"#d092ff":"#ffbd59";
      if(fx==="forest" || fx==="dust") {
        for(let i=0;i<3;i++) {
          const x=w*(.29+i*.23)+Math.sin(.36*t+i)*w*.04;
          const g=ctx.createRadialGradient(x,h*.6,0,x,h*.6,w*.34);
          g.addColorStop(0,"#b6dafe24");g.addColorStop(1,"#b6dafe00");
          ctx.fillStyle=g;ctx.fillRect(0,0,w,h);
        }
      }
      if (fx==="burst" || fx==="pulse") {
        const pulse=Math.pow(Math.max(0,Math.cos((t-.3)*tau/1.14)),5);
        glow(w*.5,h*.45,h*.4,"#bf56ff",.25+pulse*.29);
        for(let i=0;i<3;i++){
          const a=(t*.42+i/3)%1;
          ctx.strokeStyle="rgba(255,214,162,"+(.54*(1-a))+")";ctx.lineWidth=1.5*unit;
          ctx.beginPath();ctx.ellipse(w*.5,h*.45,(.09+.4*a)*h,(.035+.13*a)*h,t*.3+i,0,tau);ctx.stroke();
        }
        if(fx==="burst") glow(w*.5,h*.45,w,"#ffe5bc",Math.pow(p,6)*.92);
      }
      if(fx==="shadow" || fx==="omen") {
        for (let i=0;i<11;i++) {
          const x=w*(i%2?.94:.06)+Math.sin(t*.8+i)*w*.08;
          const y=h*((i/11+1-t*.1%1)%1);
          glow(x,y,h*.33,"#9d23ca",.1);
        }
      }
      if(fx==="wax" || fx==="dawn" || fx==="sun") glow(w*.62,h*.24,h*.78,"#ffb35a",.09+.035*Math.sin(t*3));
      const count=fx==="forest"?65:fx==="fade"?14:48;
      for(let i=0;i<count;i++) {
        const d=dots[i], size=(.5+1.6*d.z)*unit;
        let x=d.x*w+Math.sin(d.y*11+t*.86)*h*.037, y=((d.y+1-t*(.023+.06*d.z))%1)*h;
        if(fx==="burst" || fx==="pulse") {
          const a=t*1.6+d.x*50;
          x=w*.5+Math.cos(a)*h*(.05+d.z*.34)*(.55+p);
          y=h*(.82-(d.y+t*.19)%1*.76);
        }
        if(fx==="sea") {x=w*(.52+d.x*.42);y=h*(.49+d.y*.46);}
        const opacity=Math.pow(Math.sin(i*3.13+d.x*44+t*(1+d.z)),2);
        if(d.z>.44)glow(x,y,size*6,color,opacity*.49);
        ctx.globalAlpha=opacity;ctx.fillStyle=cold?"#e1fcff":"#fff2b3";
        ctx.beginPath();ctx.ellipse(x,y,fx==="sea"?size*3:size,size,0,0,tau);ctx.fill();
        ctx.globalAlpha=1;
      }
    }
    if(fx==="midnight" || fx==="hour") clockFace(w,h,t,fx==="hour");
    if(fx==="fade"){ctx.fillStyle="rgba(8,5,16,"+(.15+Math.pow(p,3)*.74)+")";ctx.fillRect(0,0,w,h);}
    ctx.restore();
  }
  // Циферблат рисуется отдельно, чтобы обе стрелки двигались с правильным отношением скоростей.
  function clockFace(w,h,t,running) {
    const tau=Math.PI*2;
    ctx.save();
    ctx.translate(w*.5,h*.5);ctx.scale(h/560,h/560);
    const gold=ctx.createLinearGradient(-165,-185,140,200);
    ["#a15927","#ffe5a0","#ba703b","#ffe7ac","#764026"].forEach((c,i)=>gold.addColorStop(i*.25,c));
    const ink=ctx.createRadialGradient(-40,-80,10,0,0,235);
    ink.addColorStop(0,"#42304b");ink.addColorStop(.8,"#1b142a");ink.addColorStop(1,"#0f0915");
    function ring(r,width,fill) {
      ctx.beginPath();ctx.arc(0,0,r,0,tau);
      if(fill){ctx.fillStyle=fill;ctx.fill();}
      ctx.lineWidth=width;ctx.strokeStyle=gold;ctx.stroke();
    }
    ctx.shadowColor="#070311";ctx.shadowBlur=27;ring(242,9,ink);
    ctx.shadowBlur=0;ring(232,2);ring(211,1.3);ring(154,2);ring(148,1);
    ctx.fillStyle=gold;ctx.textAlign="center";ctx.textBaseline="middle";
    ctx.font="600 32px Cormorant, Georgia, serif";
    const roman=["XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"];
    for(let i=0;i<60;i++) {
      ctx.save();ctx.rotate(i*tau/60);
      ctx.fillRect(-1.3,-228,2.6,i%5?7:15);
      if(!(i%5)){
        ctx.fillText(roman[i/5],0,-182);
        ctx.beginPath();ctx.moveTo(0,-144);ctx.lineTo(13,-63);ctx.lineTo(0,-30);
        ctx.lineTo(-13,-63);ctx.closePath();ctx.strokeStyle="#bf8e5366";ctx.stroke();
      }
      ctx.restore();
    }
    ring(67,1);ring(58,2);ring(25,2);
    // В прологе подрагивает только секундная стрелка. В финале проходит час.
    const u=Math.min(1,Math.max(0,(t-.36)/2.34));
    const hour=running?(reduced?1:u*u*(3-2*u)):0;
    function hand(angle,length,breadth){
      ctx.save();ctx.rotate(angle);
      ctx.fillStyle=gold;ctx.strokeStyle="#34192b";ctx.lineWidth=1.5;
      ctx.beginPath();ctx.moveTo(0,-length);ctx.lineTo(breadth,-length*.73);ctx.lineTo(breadth*.4,-length*.59);
      ctx.lineTo(breadth*.42,18);ctx.lineTo(0,38);ctx.lineTo(-breadth*.42,18);
      ctx.lineTo(-breadth*.4,-length*.59);ctx.lineTo(-breadth,-length*.73);ctx.closePath();ctx.fill();ctx.stroke();ctx.restore();
    }
    hand(tau*hour/12,132,13);hand(tau*hour,208,8);
    if(!running){
      ctx.save();ctx.rotate(.55+Math.exp(-7*(t%1))*Math.sin(23*t)*.08);
      ctx.fillStyle="#e7745b";ctx.fillRect(-1.25,-197,2.5,235);ctx.restore();
    }
    ring(13,4,"#9e254a");ring(4,1,"#ffe69e");ctx.restore();
  }
  return {init,keys,onTurn,intro,ending,get active(){return !!sequence;}};
})();
