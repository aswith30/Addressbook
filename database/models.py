from sqlalchemy import Column, Integer, String, Date, create_engine
from sqlalchemy.orm import declarative_base

Base = declarative_base()

class Contact(Base):
    __tablename__ = 'contacts'

    id = Column(Integer, primary_key=True, autoincrement=True)
    name = Column(String(100), nullable=False)
    mobile = Column(String(20), nullable=False)
    email = Column(String(100), nullable=True)
    birthday = Column(Date, nullable=True)

    def __repr__(self):
        return f"<Contact(name='{self.name}', mobile='{self.mobile}')>"

# To create tables directly (if alembic is not used)
# engine = create_engine('sqlite:///addressbook.db')
# Base.metadata.create_all(engine)
