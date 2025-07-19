document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('report-form');
  const resultBox = document.getElementById('report-result');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    resultBox.innerHTML = '';

    const s_date = form.s_date.value;
    const f_date = form.f_date.value;
    const mode = form.mode.value;

    if (!f_date) {
      resultBox.innerHTML = `<p class="error">this field is required.</p>`;
      return;
    }

    try {
      const res = await fetch(`/api/report?from=${s_date}&to=${f_date}&type=${mode}`, {
        method: 'GET',
        credentials: 'include'
      });

      const text = await res.text();

      if (!res.ok) {
        throw new Error(text || res.statusText);
      }

      resultBox.innerHTML = `<h2>Report Results</h2><pre>${text}</pre>`;
    } catch (err) {
      resultBox.innerHTML = `<p class="error">Failed to load report: ${err.message}</p>`;
    }
  });

  document.getElementById('btn-toggle-theme')?.addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout')?.addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => {
      window.location.href = 'login';
    })
  );
});