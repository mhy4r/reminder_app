document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('login-form');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    const userEl = form.username;
    const pwdEl = form.password;
    let valid = true;

    if (!userEl.value) {
      userEl.nextElementSibling.textContent = 'Username is required';
      valid = false;
    } else {
      userEl.nextElementSibling.textContent = '';
    }

    if (!userEl.value) {
      pwdEl.nextElementSibling.textContent = 'Password is required';
      valid = false;
    } else {
      pwdEl.nextElementSibling.textContent = '';
    }

    if (!valid) return;

    try {
      await apiPost('/login', {
        username: userEl.value,
        password: pwdEl.value
      });
      window.location.href = 'main';
    } catch (err) {
      pwdEl.nextElementSibling.textContent = err.message || 'Login failed';
    }
  });
});
