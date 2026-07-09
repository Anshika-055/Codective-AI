// Teacher-specific JavaScript

document.addEventListener('DOMContentLoaded', function() {
    // Assignment creation form validation
    const createAssignmentForm = document.querySelector('.create-form');
    if (createAssignmentForm) {
        const deadlineInput = document.getElementById('deadline');
        const today = new Date().toISOString().split('T')[0];
        deadlineInput.setAttribute('min', today);
        
        createAssignmentForm.addEventListener('submit', function(e) {
            const title = document.getElementById('title').value.trim();
            const description = document.getElementById('description').value.trim();
            
            if (!title || !description) {
                e.preventDefault();
                showNotification('Please fill in all required fields', 'error');
                return;
            }
            
            if (title.length < 3) {
                e.preventDefault();
                showNotification('Assignment title must be at least 3 characters long', 'error');
                return;
            }
            
            if (description.length < 10) {
                e.preventDefault();
                showNotification('Assignment description must be at least 10 characters long', 'error');
                return;
            }
        });
    }
    
    // File selection for similarity analysis
    const fileCheckboxes = document.querySelectorAll('.file-item input[type="checkbox"]');
    const analyzeBtn = document.getElementById('analyze-btn');
    
    if (fileCheckboxes.length > 0 && analyzeBtn) {
        fileCheckboxes.forEach(checkbox => {
            checkbox.addEventListener('change', function() {
                const checkedCount = document.querySelectorAll('.file-item input[type="checkbox"]:checked').length;
                analyzeBtn.disabled = checkedCount < 2;
            });
        });
    }
    
    // Radio button selection for AI similarity
    const fileRadios = document.querySelectorAll('.file-item input[type="radio"]');
    const aiAnalyzeBtn = document.querySelector('#analyze-btn');
    
    if (fileRadios.length > 0 && aiAnalyzeBtn) {
        fileRadios.forEach(radio => {
            radio.addEventListener('change', function() {
                aiAnalyzeBtn.disabled = false;
            });
        });
    }
    
    // Statistics chart on dashboard
    const statsContainer = document.querySelector('.dashboard-stats');
    if (statsContainer) {
        createStatsChart();
    }
});

function createStatsChart() {
    // This would create a chart showing assignment statistics
    // Implementation depends on charting library used (Chart.js, D3.js, etc.)
    
    // Example using Chart.js (if included)
    const canvas = document.createElement('canvas');
    canvas.id = 'stats-chart';
    
    const chartContainer = document.createElement('div');
    chartContainer.className = 'chart-container';
    chartContainer.appendChild(canvas);
    
    const statsSection = document.querySelector('.dashboard-stats');
    if (statsSection) {
        statsSection.appendChild(chartContainer);
        
        // Fetch stats data from API
        fetch('/api/teacher/stats')
            .then(response => response.json())
            .then(data => {
                // Create chart with data
                new Chart(canvas, {
                    type: 'bar',
                    data: {
                        labels: data.labels,
                        datasets: [{
                            label: 'Submissions',
                            data: data.submissions,
                            backgroundColor: 'rgba(79, 70, 229, 0.7)',
                            borderColor: 'rgba(79, 70, 229, 1)',
                            borderWidth: 1
                        }]
                    },
                    options: {
                        responsive: true,
                        maintainAspectRatio: false,
                        scales: {
                            y: {
                                beginAtZero: true,
                                ticks: {
                                    precision: 0
                                }
                            }
                        }
                    }
                });
            })
            .catch(error => {
                console.error('Error fetching stats:', error);
            });
    }
}

// Function to export similarity results
function exportResults(resultData, assignmentTitle) {
    const dataStr = JSON.stringify(resultData, null, 2);
    const dataUri = 'data:application/json;charset=utf-8,'+ encodeURIComponent(dataStr);
    
    const exportFileDefaultName = `${assignmentTitle.replace(/\s+/g, '_')}_similarity_results.json`;
    
    const linkElement = document.createElement('a');
    linkElement.setAttribute('href', dataUri);
    linkElement.setAttribute('download', exportFileDefaultName);
    linkElement.click();
}
    function renderClusterGraph(clusterData) {
    const samples = clusterData.samples;

    if (!samples || samples.length === 0) {
        console.warn("No cluster data available");
        return;
    }

    const traces = [];

    samples.forEach(s => {
        traces.push({
            x: [s.x + (Math.random()*0.02 - 0.01)],
            y: [s.y + (Math.random()*0.02 - 0.01)],
            mode: "markers+text",
            type: "scatter",
            name: s.student.username,
            text: [s.student.username],
            textposition: "top center",
            marker: {
                size: 14,
                color: s.cluster,   // ❗ SAME COLOR FOR SAME CLUSTER
            }
        });
    });

    Plotly.newPlot("cluster-chart", traces, {
        title: "Cluster Grouping of Student Submissions",
        xaxis: { title: "Axis 1 (PCA)" },
        yaxis: { title: "Axis 2 (PCA)" },
        hovermode: "closest"
    });
}

// ===============================
// AI SIMILARITY RESULT RENDERING
// ===============================
function renderAiSimilarityResult(data) {
    // AI probability
    const aiScoreEl = document.getElementById("ai-score");
    if (aiScoreEl && data.ai_probability !== undefined) {
        aiScoreEl.innerText = (data.ai_probability * 100).toFixed(1) + "%";
    }

    // Label / conclusion
    const conclusionEl = document.getElementById("ai-conclusion");
    if (conclusionEl && data.conclusion) {
        conclusionEl.innerText = data.conclusion;
    }

    // Feature breakdown
    if (data.features) {
        const map = {
            token_similarity: "token-sim",
            structure_similarity: "structure-sim",
            variable_naming: "variable-sim",
            logic_flow: "logic-sim",
            comments: "comment-sim"
        };

        Object.keys(map).forEach(key => {
            const el = document.getElementById(map[key]);
            if (el && data.features[key]) {
                el.innerText = data.features[key];
            }
        });
    }

    // Reference solution
    const refEl = document.getElementById("reference-solution");
    if (refEl && data.reference_solution) {
        refEl.textContent = data.reference_solution;
    }
}
