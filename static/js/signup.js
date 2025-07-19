document.addEventListener('DOMContentLoaded', () => {
  const form = document.getElementById('signup-form');

  form.addEventListener('submit', async e => {
    e.preventDefault();
    const userEl = form.username;
    const passEl = form.password;
    let valid = true;

    if (!userEl.value.trim()) {
      userEl.nextElementSibling.textContent = 'Username is required';
      valid = false;
    } else {
      userEl.nextElementSibling.textContent = '';
    }

    if (passEl.value.length < 1) {
      passEl.nextElementSibling.textContent = 'Password must be at least 6 characters';
      valid = false;
    } else {
      passEl.nextElementSibling.textContent = '';
    }

    if (!valid) return;

    try {
      await apiPost('/signup', {
        username: userEl.value,
        password: passEl.value
      });
      window.location.href = 'main';
    } catch (err) {
      passEl.nextElementSibling.textContent = err.message || 'Signup failed';
    }
  });
});
