// Excepcion para errores de indice, validacion o almacenamiento de tareas.
public class TaskException extends Exception {
    private static final long serialVersionUID = 1L;

    public TaskException(String message) {
        super(message);
    }
}
