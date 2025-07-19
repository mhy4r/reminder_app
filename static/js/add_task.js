document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('add-task-form');
  const responseBox = document.getElementById('response');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    responseBox.textContent = '';

    const title = form.title.value.trim();
    const date = form.date.value;
    const time = form.time.value;
    const description = form.description.value.trim();

    let valid = true;
    if (!title) {
      form.title.nextElementSibling.textContent = 'Title is required';
      valid = false;
    } else {
      form.title.nextElementSibling.textContent = '';
    }

    if (!date) {
      form.date.nextElementSibling.textContent = 'Date is required';
      valid = false;
    } else {
      form.date.nextElementSibling.textContent = '';
    }

    if (time === '' || time < 0 || time > 23) {
      form.time.nextElementSibling.textContent = 'Time must be 0–23';
      valid = false;
    } else {
      form.time.nextElementSibling.textContent = '';
    }

    if (!valid) return;

    try {
      await apiPost('/add_task', {
        title,
        date,
        time,
        description
      });
      window.location.href = 'main';
    } catch (err) {
      responseBox.textContent = err.message || 'Task creation failed.';
    }
  });

  document.getElementById('btn-toggle-theme').addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout').addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login')
  );
});
