document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('delete-task-form');
  const responseBox = document.getElementById('response');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    responseBox.textContent = '';

    const taskId = form.task_id.value.trim();

    if (!taskId) {
      form.task_id.nextElementSibling.textContent = 'Task ID is required';
      return;
    } else {
      form.task_id.nextElementSibling.textContent = '';
    }

    try {
      await apiPost('/task/delete', { task_id: taskId });
      window.location.href = 'main';
    } catch (err) {
      responseBox.textContent = err.message || 'Failed to delete task';
    }
  });

  document.getElementById('btn-toggle-theme').addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout').addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login')
  );
});
