# Employee Payroll Management System

A console-based C++ application containerized with Docker and deployed via a CI/CD pipeline using GitHub Actions.

## Features
- Add employees with department, salary, and hours worked
- Auto-calculates HRA, DA, overtime pay, PF, income tax
- Generates formatted payslips
- View all employees with salary summary
- Search payslip by Employee ID
- Data persisted to file

## Tech Stack
| Tool | Purpose |
|------|---------|
| C++ | Core application |
| Docker | Containerization (multi-stage build) |
| GitHub Actions | CI/CD pipeline |
| Docker Hub | Container registry |

## Salary Calculation Logic
| Component | Formula |
|-----------|---------|
| HRA | 20% of Basic |
| DA | 10% of Basic |
| Overtime | (Basic / 160) × 1.5 × OT hours |
| **Gross** | Basic + HRA + DA + Overtime |
| PF Deduction | 12% of Gross |
| Tax | 5% / 10% / 20% based on slab |
| **Net Pay** | Gross − PF − Tax |

## Run Locally with Docker

```bash
# Build
docker build -t payroll-system .

# Run
docker run -it payroll-system
```

## CI/CD Pipeline

On every `git push` to `main`:
1. GitHub Actions builds the Docker image
2. Pushes it to Docker Hub automatically
3. Runs a smoke test to verify the container starts

## Setup GitHub Secrets

Go to your repo → Settings → Secrets → Add:
- `DOCKER_USERNAME` — your Docker Hub username
- `DOCKER_PASSWORD` — your Docker Hub password or access token
