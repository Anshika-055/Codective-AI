// Student-specific JavaScript

document.addEventListener('DOMContentLoaded', function() {
    // File upload preview
    const fileInput = document.getElementById('file');
    if (fileInput) {
        fileInput.addEventListener('change', function() {
            const file = this.files[0];
            if (file) {
                const fileInfo = document.getElementById('file-info');
                if (fileInfo) {
                    fileInfo.innerHTML = `
                        <div class="file-preview">
                            <div class="file-name">${file.name}</div>
                            <div class="file-size">${formatFileSize(file.size)}</div>
                        </div>
                    `;
                }
            }
        });
    }
    
    // Assignment card hover effects
    const assignmentCards = document.querySelectorAll('.assignment-card');
    assignmentCards.forEach(card => {
        card.addEventListener('mouseenter', function() {
            this.style.transform = 'translateY(-5px)';
        });
        
        card.addEventListener('mouseleave', function() {
            this.style.transform = 'translateY(0)';
        });
    });
    
    // Countdown timer for assignment deadlines
    const deadlineElements = document.querySelectorAll('.deadline');
    deadlineElements.forEach(element => {
        const deadlineText = element.textContent;
        const deadlineDate = new Date(deadlineText.replace('Deadline: ', ''));
        
        if (!isNaN(deadlineDate.getTime())) {
            updateCountdown(element, deadlineDate);
            setInterval(() => updateCountdown(element, deadlineDate), 60000); // Update every minute
        }
    });
});

function updateCountdown(element, deadlineDate) {
    const now = new Date();
    const timeDiff = deadlineDate - now;
    
    if (timeDiff <= 0) {
        element.textContent = 'Expired';
        element.parentElement.classList.add('expired');
        return;
    }
    
    const days = Math.floor(timeDiff / (1000 * 60 * 60 * 24));
    const hours = Math.floor((timeDiff % (1000 * 60 * 60 * 24)) / (1000 * 60 * 60));
    
    let countdownText = 'Deadline: ';
    if (days > 0) {
        countdownText += `${days} day${days > 1 ? 's' : ''} `;
    }
    
    if (hours > 0 || days === 0) {
        countdownText += `${hours} hour${hours > 1 ? 's' : ''}`;
    }
    
    element.textContent = countdownText;
}