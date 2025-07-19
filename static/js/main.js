document.addEventListener('DOMContentLoaded', () => {
  const logoutBtn = document.getElementById('btn-logout');
  logoutBtn.addEventListener('click', () => {
    fetch('/logout', { method: 'POST', credentials: 'include' })
      .then(() => window.location.href = 'login');
  });

  const themeBtn = document.getElementById('btn-toggle-theme');
  themeBtn.addEventListener('click', () => {
    document.documentElement.classList.toggle('dark');
  });
});
