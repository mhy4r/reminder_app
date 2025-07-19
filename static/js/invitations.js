document.addEventListener('DOMContentLoaded', () => {
  const container = document.getElementById('invite-list');

  async function loadInvites() {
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

      container.innerHTML = '<h2 style="margin-bottom:1rem;">You’ve been invited to:</h2>';
      const list = document.createElement('ul');
      list.style.listStyle = 'none';
      list.style.padding = 0;

      invites.forEach(inv => {
        const item = document.createElement('li');
        item.style.padding = '0.75rem 1rem';
        item.style.borderBottom = '1px solid #eee';

        item.innerHTML = `
          <div>
            <strong>${inv.title || 'Untitled'}</strong><br/>
            From: ${inv.from || 'Unknown'}<br/>
            Date: ${inv.date || 'N/A'}<br/>
            <small>${inv.description || ''}</small>
          </div>
          <div class="invite-actions" style="margin-top:0.5rem;">
            <button class="btn-primary btn-accept" data-id="${inv.id}">Accept</button>
            <button class="btn-secondary btn-reject" data-id="${inv.id}">Reject</button>
          </div>
        `;
        list.appendChild(item);
      });

      container.appendChild(list);

      document.querySelectorAll('.btn-accept').forEach(btn => {
        btn.addEventListener('click', () => respond(inviteId(btn), true));
      });
      document.querySelectorAll('.btn-reject').forEach(btn => {
        btn.addEventListener('click', () => respond(inviteId(btn), false));
      });
    } catch (err) {
      container.innerHTML = `<p class="error">Failed to load invitations: ${err.message}</p>`;
    }
  }

  function inviteId(button) {
    return button.getAttribute('data-id');
  }

  async function respond(id, accept) {
    try {
      await apiPost(accept ? '/invitations/accept' : '/invitations/reject', {
        invitation_id: id
      });
      await loadInvites();
    } catch (err) {
      alert(`Failed to ${accept ? 'accept' : 'reject'}: ${err.message}`);
    }
  }

  loadInvites();

  document.getElementById('btn-toggle-theme')?.addEventListener('click', () =>
    document.documentElement.classList.toggle('dark')
  );
  document.getElementById('btn-logout')?.addEventListener('click', () =>
    fetch('/logout', { method: 'POST', credentials: 'include' }).then(() => location.href = 'login.html')
  );
});
