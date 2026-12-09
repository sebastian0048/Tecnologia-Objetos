import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

// Gestiona la coleccion de tareas, sus validaciones y el acceso al almacenamiento.
public class TaskModel {
    private List<Task> tasks;
    private final Storage<Task> storage;

    public TaskModel(Storage<Task> storage) {
        this.storage = storage;
        this.tasks = new ArrayList<>();
    }

    public Task addTask(String taskName) throws TaskException {
        if (taskName == null || taskName.trim().isEmpty()) {
            throw new TaskException("el nombre de la tarea no puede estar vacio");
        }
        Task task = new Task(taskName.trim());
        tasks.add(task);
        return task;
    }

    public Task completeTask(int index) throws TaskException {
        Task task = findTask(index);
        task.complete();
        return task;
    }

    public String updateTask(int index, String newName) throws TaskException {
        if (newName == null || newName.trim().isEmpty()) {
            throw new TaskException("el nuevo nombre de la tarea no puede estar vacio");
        }
        Task task = findTask(index);
        String oldName = task.getName();
        task.setName(newName.trim());
        return oldName;
    }

    public Task deleteTask(int index) throws TaskException {
        Task task = findTask(index);
        tasks.remove(index);
        return task;
    }

    public int saveTasks() throws TaskException {
        storage.save(tasks);
        return tasks.size();
    }

    public int loadTasks() throws TaskException {
        tasks = new ArrayList<>(storage.load());
        return tasks.size();
    }

    public List<Task> getTasks() {
        return Collections.unmodifiableList(tasks);
    }

    private Task findTask(int index) throws TaskException {
        if (index < 0 || index >= tasks.size()) {
            throw new TaskException("no existe una tarea con el indice " + index);
        }
        return tasks.get(index);
    }
}
