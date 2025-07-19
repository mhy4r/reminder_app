document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('edit-task-form');
  const responseBox = document.getElementById('response');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    responseBox.textContent = '';

    const taskId = form.task_id.value.trim();
    const title = form.title.value.trim();
    const desc  = form.description.value.trim();
    const date  = form.date.value;
    const time  = form.time.value;

    if (!taskId) {
      form.task_id.nextElementSibling.textContent = 'Task ID is required';
      return;
    } else {
      form.task_id.nextElementSibling.textContent = '';
    }

    if (!title && !desc && !date && time === '') {
      responseBox.textContent = 'You must change at least one field.';
      return;
    }

    const payload = {
      task_id: taskId
    };
    if (title) payload.title = title;
    if (desc)  payload.description = desc;
    if (date)  payload.date = date;
    if (time !== '') payload.time = time;

    try {
      await apiPost('/edit_task', payload);
      window.location.href = 'main';
    } catch (err) {
      responseBox.textContent = err.message || 'Failed to update task';
    }
  });

  document.getElementById('btn-toggle-theme').addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout').addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login')
  );
});
