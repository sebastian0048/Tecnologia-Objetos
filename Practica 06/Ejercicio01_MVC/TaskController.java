// Coordina las acciones del usuario entre el modelo y la vista.
public class TaskController {
    private final TaskModel model;
    private final TaskView view;

    public TaskController(TaskModel model, TaskView view) {
        this.model = model;
        this.view = view;
    }

    public void addTask(String taskName) {
        try {
            Task task = model.addTask(taskName);
            view.printMessage("Tarea agregada: " + task.getName());
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void completeTask(int index) {
        try {
            Task task = model.completeTask(index);
            view.printMessage("Tarea completada: " + task.getName());
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void updateTask(int index, String newName) {
        try {
            String oldName = model.updateTask(index, newName);
            view.printMessage("Tarea actualizada: " + oldName + " ahora es " + newName.trim());
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void deleteTask(int index) {
        try {
            Task task = model.deleteTask(index);
            view.printMessage("Tarea eliminada: " + task.getName());
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void saveTasks() {
        try {
            int count = model.saveTasks();
            view.printMessage("Tareas guardadas: " + count);
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void loadTasks() {
        try {
            int count = model.loadTasks();
            view.printMessage("Tareas cargadas: " + count);
        } catch (TaskException e) {
            view.printMessage("Error: " + e.getMessage());
        }
    }

    public void displayTasks() {
        view.printTasks(model.getTasks());
    }
}
