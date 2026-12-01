/* Small enhancement: show evidence images when files have been copied into docs/assets. */
(() => {
  const dialog = document.getElementById('image-dialog');
  const full = document.getElementById('dialog-image');
  const caption = document.getElementById('dialog-caption');
  const close = document.getElementById('close-dialog');
  document.querySelectorAll('.evidence[data-photo]').forEach(frame => {
    const img = frame.querySelector('img');
    if (!img) return;
    const markLoaded = () => {
      frame.classList.remove('missing');
      frame.classList.add('loaded');
      frame.setAttribute('role','button');
      frame.setAttribute('tabindex','0');
      frame.setAttribute('aria-label', 'View full-size evidence image: ' + img.alt);
    };
    const markMissing = () => {
      frame.classList.remove('loaded');
      frame.classList.add('missing');
      frame.removeAttribute('role');
      frame.removeAttribute('tabindex');
    };
    img.addEventListener('load', markLoaded);
    img.addEventListener('error', markMissing);
    // Native HTML src loads images even if this script fails or file:// is used.
    if (img.complete) {
      if (img.naturalWidth > 0) markLoaded();
      else markMissing();
    }
    const show = () => {
      if (!frame.classList.contains('loaded') || !dialog) return;
      full.src = img.src;
      full.alt = img.alt;
      caption.textContent = img.alt;
      dialog.showModal();
    };
    frame.addEventListener('click',show);
    frame.addEventListener('keydown',ev => {if(ev.key==='Enter'||ev.key===' '){ev.preventDefault();show();}});
  });
  close?.addEventListener('click',()=>dialog.close());
  dialog?.addEventListener('click',ev=>{if(ev.target===dialog)dialog.close();});
})();


// Mobile navigation for the restored original-style header.
(() => {
  const toggle = document.querySelector('.nav-toggle');
  const nav = document.getElementById('main-nav');
  if (!toggle || !nav) return;
  toggle.addEventListener('click', () => {
    const expanded = toggle.getAttribute('aria-expanded') === 'true';
    toggle.setAttribute('aria-expanded', String(!expanded));
    nav.classList.toggle('open', !expanded);
  });
  nav.querySelectorAll('a').forEach(link => link.addEventListener('click', () => {
    nav.classList.remove('open');
    toggle.setAttribute('aria-expanded', 'false');
  }));
  document.addEventListener('keydown', event => {
    if (event.key === 'Escape') {
      nav.classList.remove('open');
      toggle.setAttribute('aria-expanded', 'false');
    }
  });
})();
