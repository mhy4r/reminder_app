document.addEventListener('DOMContentLoaded', async () => {
  const container = document.getElementById('invite-list');

  try {
    const invites = await fetch('/api/invitations', {
      method: 'GET',
      credentials: 'include'
    }).then(res => {
      if (!res.ok) throw new Error(res.statusText);
      return res.json();
    });

    if (!Array.isArray(invites) || invites.length === 0) {
      container.innerHTML = '<p>No pending invitations.</p>';
      return;
    }

    const list = document.createElement('ul');
    list.style.listStyle = 'none';
    list.style.padding = 0;

    invites.forEach(invite => {
      const item = document.createElement('li');
      item.style.padding = '0.75rem 1rem';
      item.style.borderBottom = '1px solid #eee';
      item.innerHTML = `
        <strong>${invite.title || 'Untitled Event'}</strong><br />
        From: ${invite.from || 'Unknown'}<br />
        Date: ${invite.date || 'N/A'}<br />
        <small>${invite.description || ''}</small>
      `;
      list.appendChild(item);
    });

    container.innerHTML = '<h2 style="margin-bottom:1rem;">You’ve been invited to:</h2>';
    container.appendChild(list);
  } catch (err) {
    container.innerHTML = `<p class="error">Failed to load invitations: ${err.message}</p>`;
  }

  document.getElementById('btn-toggle-theme').addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );

  document.getElementById('btn-logout').addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login')
  );
});
