document.addEventListener('DOMContentLoaded', () => {
    const form = document.getElementById('delete-task-form');
    const messageDiv = document.getElementById('message');

    form.addEventListener('submit', async (e) => {
        e.preventDefault();
        messageDiv.style.display = 'none';
        messageDiv.textContent = '';
        messageDiv.className = 'message';

        const input = document.getElementById('task-id');
        const taskId = input.value.trim();
        if (!taskId) {
            showMessage('Please enter a Task ID.', 'error');
            return;
        }

        try {
            const response = await fetch('/task/delete', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded'
                },
                credentials: 'include',
                body: new URLSearchParams({ task_id: taskId })
            });
            if (response.ok) {
                showMessage(`Task ${taskId} deleted successfully.`, 'success');
                input.value = '';
            } else {
                let errText;
                try {
                    errText = await response.text();
                } catch (_) {
                    errText = response.statusText;
                }
                showMessage(`Error deleting task ${taskId}: ${errText}`, 'error');
            }
        } catch (err) {
            showMessage(`Network error: ${err}`, 'error');
        }
    });

    function showMessage(msg, type) {
        messageDiv.textContent = msg;
        messageDiv.className = `message ${type}`;
        messageDiv.style.display = 'block';
    }
});
