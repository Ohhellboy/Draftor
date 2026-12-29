// SPDX-License-Identifier: Apache-2.0
// Ordinary links lead to standalone pages when <dialog> is unavailable.
(() => {
  const dialog = document.getElementById('developer-letter');
  if (!dialog || typeof dialog.showModal !== 'function') return;
  const sections = Array.from(dialog.querySelectorAll('.dn-copy'));
  const buttons = Array.from(dialog.querySelectorAll('[data-switch]'));
  const close = dialog.querySelector('.dn-close');
  let opener;
  function showLanguage(language) {
    const en = language === 'en';
    dialog.lang = en ? 'en' : 'zh-CN';
    dialog.setAttribute('aria-label', en ? 'A note to developers' : '写给开发者的话');
    close.textContent = en ? 'Close' : '关闭';
    buttons.forEach(button => button.setAttribute('aria-pressed', String(button.dataset.switch === language)));
    sections.forEach(section => section.hidden = section.lang !== language);
    dialog.scrollTop = 0;
  }
  document.querySelectorAll('a[data-letter]').forEach(link => {
    link.setAttribute('aria-haspopup','dialog');
    link.addEventListener('click', e => {
      if (e.defaultPrevented || e.button || e.metaKey || e.ctrlKey || e.altKey || e.shiftKey) return;
      e.preventDefault();
      opener = link;
      showLanguage(link.dataset.letter);
      dialog.showModal();
      close.focus({preventScroll:true});
    });
  });
  buttons.forEach(button => button.addEventListener('click', () => showLanguage(button.dataset.switch)));
  close.addEventListener('click', () => dialog.close());
  dialog.addEventListener('click', e => {
    if (e.target !== dialog) return;
    const b = dialog.getBoundingClientRect();
    if (e.clientX < b.left || e.clientX > b.right || e.clientY < b.top || e.clientY > b.bottom) dialog.close();
  });
  dialog.addEventListener('close', () => opener?.focus({preventScroll:true}));
  dialog.addEventListener('keydown', e => {
    if ((e.metaKey || e.ctrlKey) && e.key.toLowerCase() === 'k') { e.preventDefault(); e.stopPropagation(); }
  });
})();
