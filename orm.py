from sqlalchemy import create_engine, Column, Integer, String, ForeignKey, Table
from sqlalchemy.orm import relationship, sessionmaker, declarative_base

Base = declarative_base()

# ------------------------
# TABLA INTERMEDIA (Many-to-Many)
# ------------------------
post_etiqueta = Table(
    "post_etiqueta",
    Base.metadata,
    Column("post_id", Integer, ForeignKey("posts.id"), primary_key=True),
    Column("etiqueta_id", Integer, ForeignKey("etiquetas.id"), primary_key=True)
)

# ------------------------
# MODELOS
# ------------------------

class Usuario(Base):
    __tablename__ = "usuarios"

    id = Column(Integer, primary_key=True, autoincrement=True)
    nombre = Column(String(50), nullable=False)

    # Relación 1:N con Post
    posts = relationship("Post", back_populates="usuario")

    def __repr__(self):
        return f"<Usuario(id={self.id}, nombre={self.nombre})>"


class Post(Base):
    __tablename__ = "posts"

    id = Column(Integer, primary_key=True, autoincrement=True)
    titulo = Column(String(100), nullable=False)
    usuario_id = Column(Integer, ForeignKey("usuarios.id"))

    # Relación N:1 con Usuario
    usuario = relationship("Usuario", back_populates="posts")

    # Relación N:M con Etiqueta
    etiquetas = relationship("Etiqueta", secondary=post_etiqueta, back_populates="posts")

    def __repr__(self):
        return f"<Post(id={self.id}, titulo={self.titulo})>"


class Etiqueta(Base):
    __tablename__ = "etiquetas"

    id = Column(Integer, primary_key=True, autoincrement=True)
    nombre = Column(String(50), nullable=False)

    # Relación N:M con Post
    posts = relationship("Post", secondary=post_etiqueta, back_populates="etiquetas")

    def __repr__(self):
        return f"<Etiqueta(id={self.id}, nombre={self.nombre})>"

# Conexión (ajusta usuario, contraseña y DB)
engine = create_engine("mysql+pymysql://user19:user19@10.101.0.12:3306/ormPrueba19", echo=True)

# Crear tablas
Base.metadata.create_all(engine)

# Crear sesión
Session = sessionmaker(bind=engine)
session = Session()



# Guardar en DB
session.commit()

# ------------------------
# FUNCIONES ABM
# ------------------------
def crear_usuario(nombre):
    usuario = Usuario(nombre=nombre)
    session.add(usuario)
    session.commit()
    return usuario

def listar_usuarios():
    return session.query(Usuario).all()

def modificar_usuario(usuario_id, nuevo_nombre):
    usuario = session.get(Usuario, usuario_id)
    if usuario:
        usuario.nombre = nuevo_nombre
        session.commit()
    return usuario

def eliminar_usuario(usuario_id):
    usuario = session.get(Usuario, usuario_id)
    if usuario:
        session.delete(usuario)
        session.commit()
        return True
    return False

def crear_post(titulo, usuario_id):
    usuario = session.get(Usuario, usuario_id)
    if not usuario:
        return None
    post = Post(titulo=titulo, usuario=usuario)
    session.add(post)
    session.commit()
    return post

def listar_posts():
    return session.query(Post).all()

def modificar_post(post_id, nuevo_titulo):
    post = session.get(Post, post_id)
    if post:
        post.titulo = nuevo_titulo
        session.commit()
    return post

def eliminar_post(post_id):
    post = session.get(Post, post_id)
    if post:
        session.delete(post)
        session.commit()
        return True
    return False

def crear_etiqueta(nombre):
    etiqueta = Etiqueta(nombre=nombre)
    session.add(etiqueta)
    session.commit()
    return etiqueta

def listar_etiquetas():
    return session.query(Etiqueta).all()

def modificar_etiqueta(etiqueta_id, nuevo_nombre):
    etiqueta = session.get(Etiqueta, etiqueta_id)
    if etiqueta:
        etiqueta.nombre = nuevo_nombre
        session.commit()
    return etiqueta

def eliminar_etiqueta(etiqueta_id):
    etiqueta = session.get(Etiqueta, etiqueta_id)
    if etiqueta:
        session.delete(etiqueta)
        session.commit()
        return True
    return False

def asignar_etiqueta_a_post(post_id, etiqueta_id):
    post = session.get(Post, post_id)
    etiqueta = session.get(Etiqueta, etiqueta_id)
    if post and etiqueta:
        post.etiquetas.append(etiqueta)
        session.commit()
        return True
    return False

def quitar_etiqueta_de_post(post_id, etiqueta_id):
    post = session.get(Post, post_id)
    etiqueta = session.get(Etiqueta, etiqueta_id)
    if post and etiqueta and etiqueta in post.etiquetas:
        post.etiquetas.remove(etiqueta)
        session.commit()
        return True
    return False

# ------------------------
# MENÚ PRINCIPAL
# ------------------------
def menu():
    while True:
        print("\n=== MENÚ PRINCIPAL ===")
        print("1. Usuarios")
        print("2. Posts")
        print("3. Etiquetas")
        print("0. Salir")

        opcion = input("Seleccione una opción: ")

        if opcion == "1":
            menu_usuarios()
        elif opcion == "2":
            menu_posts()
        elif opcion == "3":
            menu_etiquetas()
        elif opcion == "0":
            print("Saliendo...")
            break
        else:
            print("Opción inválida.")

def menu_usuarios():
    while True:
        print("\n--- GESTIÓN DE USUARIOS ---")
        print("1. Crear usuario")
        print("2. Listar usuarios")
        print("3. Modificar usuario")
        print("4. Eliminar usuario")
        print("0. Volver")

        opcion = input("Seleccione una opción: ")

        if opcion == "1":
            nombre = input("Nombre del usuario: ")
            print("Usuario creado:", crear_usuario(nombre))
        elif opcion == "2":
            for u in listar_usuarios():
                print(u)
        elif opcion == "3":
            id_u = int(input("ID del usuario a modificar: "))
            nuevo_nombre = input("Nuevo nombre: ")
            print("Usuario modificado:", modificar_usuario(id_u, nuevo_nombre))
        elif opcion == "4":
            id_u = int(input("ID del usuario a eliminar: "))
            print("Eliminado:", eliminar_usuario(id_u))
        elif opcion == "0":
            break
        else:
            print("Opción inválida.")

def menu_posts():
    while True:
        print("\n--- GESTIÓN DE POSTS ---")
        print("1. Crear post")
        print("2. Listar posts")
        print("3. Modificar post")
        print("4. Eliminar post")
        print("5. Asignar etiqueta a post")
        print("6. Quitar etiqueta de post")
        print("0. Volver")

        opcion = input("Seleccione una opción: ")

        if opcion == "1":
            titulo = input("Título del post: ")
            usuario_id = int(input("ID del usuario dueño del post: "))
            print("Post creado:", crear_post(titulo, usuario_id))
        elif opcion == "2":
            for p in listar_posts():
                print(p, "-> Usuario:", p.usuario, "-> Etiquetas:", p.etiquetas)
        elif opcion == "3":
            id_p = int(input("ID del post a modificar: "))
            nuevo_titulo = input("Nuevo título: ")
            print("Post modificado:", modificar_post(id_p, nuevo_titulo))
        elif opcion == "4":
            id_p = int(input("ID del post a eliminar: "))
            print("Eliminado:", eliminar_post(id_p))
        elif opcion == "5":
            id_p = int(input("ID del post: "))
            id_e = int(input("ID de la etiqueta: "))
            print("Asignado:", asignar_etiqueta_a_post(id_p, id_e))
        elif opcion == "6":
            id_p = int(input("ID del post: "))
            id_e = int(input("ID de la etiqueta: "))
            print("Quitado:", quitar_etiqueta_de_post(id_p, id_e))
        elif opcion == "0":
            break
        else:
            print("Opción inválida.")


def menu_etiquetas():
    while True:
        print("\n--- GESTIÓN DE ETIQUETAS ---")
        print("1. Crear etiqueta")
        print("2. Listar etiquetas")
        print("3. Modificar etiqueta")
        print("4. Eliminar etiqueta")
        print("0. Volver")

        opcion = input("Seleccione una opción: ")

        if opcion == "1":
            nombre = input("Nombre de la etiqueta: ")
            print("Etiqueta creada:", crear_etiqueta(nombre))
        elif opcion == "2":
            for e in listar_etiquetas():
                print(e, "-> Posts:", e.posts)
        elif opcion == "3":
            id_e = int(input("ID de la etiqueta a modificar: "))
            nuevo_nombre = input("Nuevo nombre: ")
            print("Etiqueta modificada:", modificar_etiqueta(id_e, nuevo_nombre))
        elif opcion == "4":
            id_e = int(input("ID de la etiqueta a eliminar: "))
            print("Eliminado:", eliminar_etiqueta(id_e))
        elif opcion == "0":
            break
        else:
            print("Opción inválida.")

# ------------------------
# EJECUCIÓN
# ------------------------
if __name__ == "__main__":
    menu()

# # Obtener usuarios con sus posts
# usuarios = session.query(Usuario).all()
# for u in usuarios:
#     print(u, u.posts)

# # Obtener posts con sus etiquetas
# posts = session.query(Post).all()
# for p in posts:
#     print(p, p.etiquetas)
