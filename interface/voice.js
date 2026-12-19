"use strict";

// У игры один канал речи. Переход на другую реплику всегда отменяет предыдущую.
const voice = (() => {
  let track=null, owner="", lastLine="", note="", suspended=false;
  const enabled=()=>!prefs.mute && prefs.voice>0;
  const speaking=()=>!!track && !track.paused && !track.ended;
  function paint() {
    const b=$("repeatLine"), active=owner==="dialogue" && speaking();
    b.hidden=!voiceIndex[lastLine] || !enabled();
    b.classList.toggle("talking",active);
    b.title=active ? "Остановить реплику (V)" : "Повторить реплику (V)";
    b.setAttribute("aria-label",b.title);
    $("readAloud").hidden=!enabled();
    $("readAloud").textContent=owner==="paper" && speaking() ? "Остановить чтение" : "Голос Агаты";
    mix();
  }
  function stop() {
    const former=track;
    track=null; owner=""; suspended=false;
    if (former) {
      former.onended=former.onerror=former.onplaying=former.onpause=null;
      former.pause();
      former.removeAttribute("src");
      former.load();
    }
    paint();
  }
  function resume() {
    if (!track || !enabled() || document.hidden) return;
    const current=track;
    current.play().catch(()=>{if (track===current) stop();});
  }
  function play(key,source,paused=false) {
    stop();
    const item=voiceIndex[key];
    if (!item || !enabled()) return 0;
    const current=new Audio();
    track=current;
    owner=source;
    current.volume=prefs.voice/100;
    current.onended=current.onerror=()=>{if (track===current) stop();};
    current.onplaying=current.onpause=paint;
    current.src="../voices/"+item[0]+".wav";
    if (!paused) resume();
    return item[1];
  }
  function dialogue(force=false) {
    if (!state) return;
    const key=state.ending ? "" : state.line;
    const changed=lastLine!==key;
    lastLine=key;
    paint();
    if (isHome() || paper.active || cinema.active || $("modal").open) return;
    if (changed || force) play(key,"dialogue");
  }
  function paperVoice(text) {
    note=text;
    play(note,"paper");
  }
  function sync() {
    if (!enabled()) stop();
    else {
      if(track) track.volume=prefs.voice/100;
      paint();
    }
  }
  function init() {
    $("modal").addEventListener("close",()=>{if (owner==="sample") stop();});
    $("repeatLine").onclick=()=>owner==="dialogue" ? stop() : dialogue(true);
    $("readAloud").onclick=()=>owner==="paper" ? stop() : play(note,"paper");
    document.addEventListener("visibilitychange",()=>{
      if (!track || owner==="film") return;
      if (document.hidden) {
        suspended=!track.paused;
        track.pause();
      } else if(suspended) {
        suspended=false;
        resume();
      }
    });
  }
  return {init,stop,play,sync,dialogue,paperVoice,resume,pause:()=>track?.pause(),
          get playing(){return speaking();}};
})();
